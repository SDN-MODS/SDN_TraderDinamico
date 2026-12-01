class SDN_TraderClient
{
	protected static ref SDN_TraderClient s_Instance;

	static SDN_TraderClient GetInstance()
	{
		if (!s_Instance) s_Instance = new SDN_TraderClient();
		return s_Instance;
	}

	void SDN_TraderClient()
	{
		GetRPCManager().AddRPC(SDN_TradeConstants.RPC_ID, "SDN_CatalogResponse", this, SingeplayerExecutionType.Server);
		GetRPCManager().AddRPC(SDN_TradeConstants.RPC_ID, "SDN_TradeResponse", this, SingeplayerExecutionType.Server);
	}

	void RequestCatalog(int traderId)
	{
		if (traderId < 0) return;
		GetRPCManager().SendRPC(SDN_TradeConstants.RPC_ID, "SDN_CatalogRequest", new Param1<int>(traderId), true, NULL);
	}

	void SendTrade(int traderId, string className, int quantity, int mode)
	{
		SDN_TradeRequestPayload payload = new SDN_TradeRequestPayload();
		payload.TraderId = traderId;
		payload.ClassName = className;
		payload.Quantity = quantity;
		payload.Mode = mode;

		GetRPCManager().SendRPC(SDN_TradeConstants.RPC_ID, "SDN_TradeRequest", new Param1<ref SDN_TradeRequestPayload>(payload), true, NULL);
	}

	void SDN_CatalogResponse(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (GetGame().IsServer() && GetGame().IsMultiplayer()) return;

		Param1<ref SDN_Catalog> data;
		if (!ctx.Read(data) || !data.param1) return;

		SDN_TradeMenuUI.GetInstance().ApplyCatalog(data.param1);
	}

	void SDN_TradeResponse(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (GetGame().IsServer() && GetGame().IsMultiplayer()) return;

		Param1<ref SDN_TradeResult> data;
		if (!ctx.Read(data) || !data.param1) return;

		SDN_TradeMenuUI.GetInstance().OnTradeResult(data.param1);
	}
}
