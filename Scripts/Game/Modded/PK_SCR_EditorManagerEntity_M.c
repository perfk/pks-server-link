modded class SCR_EditorManagerEntity
{
	override void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);
		
		if (Replication.IsServer())
		{
			GetOnOpenedServer().Insert(PK_OnEditorOpenedServer);
			GetOnClosedServer().Insert(PK_OnEditorClosedServer);
		}
	}
	
	protected void PK_OnEditorOpenedServer()
	{
		// Armavision is considered a 'Limited' editor mode.
		// We only want to log when a player has actual GM powers.
		if (IsLimited())
			return;

		int playerId = GetPlayerID();
		string playerName = PK_GMAuditManager.PK_GetPlayerName(playerId);
		string obscuredId = PK_GMAuditManager.PK_ObscureID(playerId);
		
		PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 Player %2 (%3) has ENTERED Game Master mode.", PK_GMAuditManager.PK_GetDiscordTimestamp(), playerName, obscuredId));
	}
	
	protected void PK_OnEditorClosedServer()
	{
		// Don't log exit if it was a limited/Armavision session
		if (IsLimited())
			return;

		int playerId = GetPlayerID();
		string playerName = PK_GMAuditManager.PK_GetPlayerName(playerId);
		string obscuredId = PK_GMAuditManager.PK_ObscureID(playerId);

		PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 Player %2 (%3) has EXITED Game Master mode.", PK_GMAuditManager.PK_GetDiscordTimestamp(), playerName, obscuredId));
	}
}
