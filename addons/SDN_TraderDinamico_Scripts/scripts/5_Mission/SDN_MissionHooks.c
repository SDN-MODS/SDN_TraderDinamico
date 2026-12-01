modded class MissionServer
{
	void MissionServer()
	{
		SDN_TraderServer.GetInstance();
	}

	override void OnInit()
	{
		super.OnInit();
		SDN_TraderServer.GetInstance().OnServerInit();
	}

	override void OnEvent(EventType eventTypeId, Param params)
	{
		super.OnEvent(eventTypeId, params);

		if (eventTypeId != ChatMessageEventTypeID) return;

		ChatMessageEventParams chatParams = ChatMessageEventParams.Cast(params);
		if (!chatParams || chatParams.param1 != 0 || chatParams.param3 == "") return;

		SDN_TraderServer.GetInstance().OnChatCommand(chatParams.param2, chatParams.param3);
	}
}

modded class MissionGameplay
{
	void MissionGameplay()
	{
		if (GetGame() && GetGame().IsServer() && GetGame().IsMultiplayer()) return;
		SDN_TraderClient.GetInstance();
	}
}
