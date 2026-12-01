class SDN_TraderNPC extends SurvivorBase
{
	protected int m_SDN_TraderId = -1;

	void SDN_TraderNPC()
	{
		RegisterNetSyncVariableInt("m_SDN_TraderId");
		if (GetGame() && GetGame().IsServer())
		{
			SetAllowDamage(false);
			SetSynchDirty();
		}
	}

	void SetSDNTraderId(int id)
	{
		m_SDN_TraderId = id;
		SetSynchDirty();
	}

	int GetSDNTraderId()
	{
		return m_SDN_TraderId;
	}
}
