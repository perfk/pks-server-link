class PK_GMAuditManager
{
	protected static ref PK_GMAuditManager s_Instance;
	protected string m_sWebhookUrl;
	
	// Rate Limiting Constants
	protected const float BURST_MAX = 5;
	protected const float BURST_INTERVAL_MS = 2000;
	protected const float MINUTE_MAX = 30;
	protected const float MINUTE_MS = 60000;
	
	// Rate Limiting State
	protected ref array<string> m_aMessageQueue;
	protected float m_fTokensBurst = 5;
	protected float m_fTokensMinute = 30;
	protected float m_fLastRefillTime;
	protected bool m_bIsProcessingQueue = false;
	
	// Keep callbacks alive while requests are in flight
	protected ref array<ref PK_RestCallback> m_aActiveCallbacks;
	
	void PK_GMAuditManager()
	{
		m_aMessageQueue = new array<string>();
		m_aActiveCallbacks = new array<ref PK_RestCallback>();
		m_fLastRefillTime = System.GetTickCount();
	}
	
	static PK_GMAuditManager GetInstance()
	{
		if (!s_Instance)
		{
			s_Instance = new PK_GMAuditManager();
		}
		return s_Instance;
	}
	
	void PK_LoadConfig()
	{
		string configPath = "$profile:PKsServerLink_Config.json";
		
		if (!FileIO.FileExists(configPath))
		{
			PK_ServerLinkConfig config = new PK_ServerLinkConfig();
			SCR_JsonSaveContext saveContext = new SCR_JsonSaveContext();
			saveContext.WriteValue("WebhookUrl", "");
			saveContext.SaveToFile(configPath);
			Print("PKs Server Link | Created default config at " + configPath, LogLevel.WARNING);
			return;
		}
		
		SCR_JsonLoadContext loadContext = new SCR_JsonLoadContext();
		if (loadContext.LoadFromFile(configPath))
		{
			loadContext.ReadValue("WebhookUrl", m_sWebhookUrl);
			if (m_sWebhookUrl != "")
				Print("PKs Server Link | Loaded config. Webhook Active.");
		}
	}

	void PK_LogData(string message)
	{
		if (m_sWebhookUrl == "" || !Replication.IsServer())
			return;

		m_aMessageQueue.Insert(message);
		
		if (!m_bIsProcessingQueue)
			PK_ProcessQueue();
	}

	protected void PK_ProcessQueue()
	{
		if (m_aMessageQueue.IsEmpty())
		{
			m_bIsProcessingQueue = false;
			return;
		}

		m_bIsProcessingQueue = true;
		PK_UpdateTokens();

		if (m_fTokensBurst >= 1.0 && m_fTokensMinute >= 1.0)
		{
			string msg = m_aMessageQueue[0];
			m_aMessageQueue.Remove(0);
			
			m_fTokensBurst -= 1.0;
			m_fTokensMinute -= 1.0;
			
			PK_InternalSend(msg);
			
			GetGame().GetCallqueue().CallLater(PK_ProcessQueue, 200, false);
		}
		else
		{
			GetGame().GetCallqueue().CallLater(PK_ProcessQueue, 1000, false);
		}
	}

	protected void PK_UpdateTokens()
	{
		int currentTime = System.GetTickCount();
		float deltaTime = currentTime - m_fLastRefillTime;
		m_fLastRefillTime = currentTime;

		m_fTokensBurst += deltaTime * (BURST_MAX / BURST_INTERVAL_MS);
		if (m_fTokensBurst > BURST_MAX) m_fTokensBurst = BURST_MAX;

		m_fTokensMinute += deltaTime * (MINUTE_MAX / MINUTE_MS);
		if (m_fTokensMinute > MINUTE_MAX) m_fTokensMinute = MINUTE_MAX;
	}

	protected void PK_InternalSend(string message)
	{
		RestApi api = GetGame().GetRestApi();
		if (!api) return;

		string baseUrl = "https://discord.com";
		string path = m_sWebhookUrl;
		path = SCR_StringHelper.ReplaceRecursive(path, baseUrl, "");

		RestContext ctx = api.GetContext(baseUrl);
		if (!ctx) return;

		ctx.SetHeaders("Content-Type,application/json");

		string escapedMessage = message;
		escapedMessage = SCR_StringHelper.ReplaceRecursive(escapedMessage, SCR_StringHelper.DOUBLE_QUOTE, "'");

		string json = "{" + SCR_StringHelper.DOUBLE_QUOTE + "content" + SCR_StringHelper.DOUBLE_QUOTE + ": " + SCR_StringHelper.DOUBLE_QUOTE + escapedMessage + SCR_StringHelper.DOUBLE_QUOTE + "}";

		PK_RestCallback callback = new PK_RestCallback(message);
		m_aActiveCallbacks.Insert(callback);
		ctx.POST(callback, path, json);
	}

	void PK_RemoveCallback(PK_RestCallback callback)
	{
		m_aActiveCallbacks.RemoveItem(callback);
	}

	void PK_RequeueMessage(string message)
	{
		m_aMessageQueue.InsertAt(message, 0);
		if (!m_bIsProcessingQueue)
			PK_ProcessQueue();
	}

	void PK_ForceRateLimit()
	{
		m_fTokensBurst = -10.0; 
		m_fTokensMinute = -10.0;
		Print("PKs Server Link | Discord 429 Received. Backing off for 10+ seconds.", LogLevel.WARNING);
	}

	static string PK_GetDiscordTimestamp()
	{
		return string.Format("<t:%1:f>", System.GetUnixTime());
	}
	
	static string PK_GetPlayerName(int playerId)
	{
		PlayerManager pm = GetGame().GetPlayerManager();
		if (pm) return pm.GetPlayerName(playerId);
		return "Unknown Player";
	}

	static string PK_ObscureID(int playerId)
	{
		string s = playerId.ToString();
		int len = s.Length();
		if (len <= 1) return s;
		
		int half = len / 2;
		if (half < 1) half = 1;
		
		return s.Substring(0, half) + "...";
	}
}

class PK_RestCallback : RestCallback
{
	protected string m_sMessage;
	
	void PK_RestCallback(string msg)
	{
		m_sMessage = msg;
		SetOnSuccess(Internal_OnSuccess);
		SetOnError(Internal_OnError);
	}
	
	protected void Internal_OnError()
	{
		PK_GMAuditManager.GetInstance().PK_RequeueMessage(m_sMessage);
		PK_GMAuditManager.GetInstance().PK_RemoveCallback(this);
	}
	
	protected void Internal_OnSuccess()
	{
		int status = GetHttpCode();
		
		if (status == 429 || (status >= 500 && status <= 599))
		{
			PK_GMAuditManager.GetInstance().PK_RequeueMessage(m_sMessage);
			
			if (status == 429)
				PK_GMAuditManager.GetInstance().PK_ForceRateLimit();
		}
		
		PK_GMAuditManager.GetInstance().PK_RemoveCallback(this);
	}
}
