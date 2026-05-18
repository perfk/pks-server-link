modded class SCR_BaseGameMode
{
	override void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);
		
		if (Replication.IsServer())
		{
			GetGame().GetCallqueue().CallLater(PK_InitializeGMOverwatch, 1000, false);
		}
	}
	
	protected void PK_InitializeGMOverwatch()
	{
		PK_GMAuditManager.GetInstance().PK_LoadConfig();
	}
}
