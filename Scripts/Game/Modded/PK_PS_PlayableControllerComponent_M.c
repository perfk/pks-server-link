modded class PS_PlayableControllerComponent
{
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	override void RPC_AdvanceGameState(SCR_EGameModeState state)
	{
		// Identify who sent this RPC
		PlayerController pc = PlayerController.Cast(GetOwner());
		if (pc)
		{
			int playerId = pc.GetPlayerId();
			string gmName = PK_GMAuditManager.PK_GetPlayerName(playerId);
			string obscuredId = PK_GMAuditManager.PK_ObscureID(playerId);
			
			// If state is NULL, it means 'Advance to next state'
			SCR_EGameModeState targetState = state;
			if (state == SCR_EGameModeState.NULL)
			{
				PS_GameModeCoop gameMode = PS_GameModeCoop.Cast(GetGame().GetGameMode());
				if (gameMode)
				{
					// Simple logic to predict next state for the log
					SCR_EGameModeState currentState = gameMode.GetState();
					if (currentState == SCR_EGameModeState.PREGAME) targetState = SCR_EGameModeState.SLOTSELECTION;
					else if (currentState == SCR_EGameModeState.SLOTSELECTION) targetState = SCR_EGameModeState.BRIEFING;
					else if (currentState == SCR_EGameModeState.BRIEFING) targetState = SCR_EGameModeState.GAME;
				}
			}

			// Log the state change
			string stateName = typename.EnumToString(SCR_EGameModeState, targetState);
			PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 GM %2 (%3) ADVANCED lobby state to: %4", PK_GMAuditManager.PK_GetDiscordTimestamp(), gmName, obscuredId, stateName));
		}
		
		super.RPC_AdvanceGameState(state);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	override void RPC_SetPlayerPlayable(int playerId, RplId playableId)
	{
		// Identify the sender
		PlayerController senderPc = PlayerController.Cast(GetOwner());
		if (senderPc)
		{
			int senderId = senderPc.GetPlayerId();
			string senderName = PK_GMAuditManager.PK_GetPlayerName(senderId);
			string targetName = PK_GMAuditManager.PK_GetPlayerName(playerId);
			
			string obscuredSenderId = PK_GMAuditManager.PK_ObscureID(senderId);
			string obscuredTargetId = PK_GMAuditManager.PK_ObscureID(playerId);
			
			string slotName = "None/Unslotted";
			string factionKey = "N/A";
			if (playableId != RplId.Invalid())
			{
				PS_PlayableManager playableManager = PS_PlayableManager.GetInstance();
				PS_PlayableContainer playableContainer = playableManager.GetPlayableById(playableId);
				if (playableContainer)
				{
					slotName = playableContainer.GetName();
					factionKey = playableContainer.GetFactionKey();
				}
			}

			// DISTINGUISH: Is this a GM move or a self-selection?
			if (senderId != playerId)
			{
				// AUDIT: Admin is forcing someone else into a slot
				PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 GM %2 (%3) assigned Player %4 (%5) to slot: %6 [%7]", PK_GMAuditManager.PK_GetDiscordTimestamp(), senderName, obscuredSenderId, targetName, obscuredTargetId, slotName, factionKey));
			}
			else
			{
				// TELEMETRY: Player is choosing their own slot
				PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 Player %2 (%3) selected slot: %4 [%5]", PK_GMAuditManager.PK_GetDiscordTimestamp(), senderName, obscuredSenderId, slotName, factionKey));
			}
		}
		
		super.RPC_SetPlayerPlayable(playerId, playableId);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	override void RPC_KickPlayer(int playerId)
	{
		// Identify who sent this RPC
		PlayerController pc = PlayerController.Cast(GetOwner());
		if (pc)
		{
			int gmId = pc.GetPlayerId();
			string gmName = PK_GMAuditManager.PK_GetPlayerName(gmId);
			string targetName = PK_GMAuditManager.PK_GetPlayerName(playerId);
			
			string obscuredGmId = PK_GMAuditManager.PK_ObscureID(gmId);
			string obscuredTargetId = PK_GMAuditManager.PK_ObscureID(playerId);
			
			PK_GMAuditManager.GetInstance().PK_LogData(string.Format("%1 GM %2 (%3) KICKED Player %4 (%5) via Lobby Menu", PK_GMAuditManager.PK_GetDiscordTimestamp(), gmName, obscuredGmId, targetName, obscuredTargetId));
		}
		
		super.RPC_KickPlayer(playerId);
	}
}
