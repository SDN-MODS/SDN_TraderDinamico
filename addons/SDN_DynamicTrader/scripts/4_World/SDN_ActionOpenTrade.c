class SDN_ActionOpenTrade: ActionInteractBase
{
	void SDN_ActionOpenTrade()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_HUDCursorIcon = CursorIcons.CloseHood;
	}

	override void CreateConditionComponents()
	{
		m_ConditionTarget = new CCTObject(3);
		m_ConditionItem = new CCINone;
	}

	override string GetText()
	{
		return "Negociar";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target) return false;

		SDN_TraderNPC npc = SDN_TraderNPC.Cast(target.GetObject());
		if (!npc) return false;

		return npc.GetSDNTraderId() >= 0;
	}

	override void OnStartClient(ActionData action_data)
	{
		super.OnStartClient(action_data);

		if (!action_data || !action_data.m_Target) return;

		SDN_TraderNPC npc = SDN_TraderNPC.Cast(action_data.m_Target.GetObject());
		if (!npc) return;

		SDN_TraderClient.GetInstance().RequestCatalog(npc.GetSDNTraderId());
	}
}
