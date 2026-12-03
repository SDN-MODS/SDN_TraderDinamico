class SDN_TraderServer
{
	protected static ref SDN_TraderServer s_Instance;

	static SDN_TraderServer GetInstance()
	{
		if (!s_Instance) s_Instance = new SDN_TraderServer();
		return s_Instance;
	}

	protected ref SDN_TradersFile m_Traders;
	protected ref SDN_SpawnPointsFile m_SpawnPoints;
	protected ref SDN_EconomyFile m_Economy;
	protected ref SDN_RulesFile m_Rules;
	protected ref SDN_CurrencyFile m_Currency;
	protected ref SDN_AdminFile m_Admin;
	protected ref map<int, ref map<string, int>> m_Stock;
	protected ref map<int, ref SDN_TraderNPC> m_Npcs;
	protected ref map<int, ref SDN_TraderDef> m_TraderById;
	protected ref map<string, int> m_LastTradeTime;
	protected string m_LogDate;

	void SDN_TraderServer()
	{
		m_Stock = new map<int, ref map<string, int>>();
		m_Npcs = new map<int, ref SDN_TraderNPC>();
		m_TraderById = new map<int, ref SDN_TraderDef>();
		m_LastTradeTime = new map<string, int>();

		GetRPCManager().AddRPC(SDN_TradeConstants.RPC_ID, "SDN_CatalogRequest", this, SingeplayerExecutionType.Client);
		GetRPCManager().AddRPC(SDN_TradeConstants.RPC_ID, "SDN_TradeRequest", this, SingeplayerExecutionType.Client);
	}

	void OnServerInit()
	{
		EnsureDirectories();
		RotateLogIfNeeded();
		WriteDefaultConfigs();
		LoadAllConfigs();
		LoadState();
		SpawnTraders();
		ScheduleRestock();
		Log("SDN_DynamicTrader inicializado. Traders: " + m_Traders.Traders.Count().ToString());
	}

	protected void EnsureDirectories()
	{
		if (!FileExist(SDN_ConfigPaths.CONFIG_ROOT)) MakeDirectory(SDN_ConfigPaths.CONFIG_ROOT);
		if (!FileExist(SDN_ConfigPaths.LOG_ROOT)) MakeDirectory(SDN_ConfigPaths.LOG_ROOT);
	}

	protected void WriteDefaultConfigs()
	{
		if (!FileExist(SDN_ConfigPaths.FILE_CURRENCY))
			JsonFileLoader<SDN_CurrencyFile>.JsonSaveFile(SDN_ConfigPaths.FILE_CURRENCY, BuildDefaultCurrency());

		if (!FileExist(SDN_ConfigPaths.FILE_SPAWN_POINTS))
			JsonFileLoader<SDN_SpawnPointsFile>.JsonSaveFile(SDN_ConfigPaths.FILE_SPAWN_POINTS, BuildDefaultSpawnPoints());

		if (!FileExist(SDN_ConfigPaths.FILE_TRADERS))
			JsonFileLoader<SDN_TradersFile>.JsonSaveFile(SDN_ConfigPaths.FILE_TRADERS, BuildDefaultTraders());

		if (!FileExist(SDN_ConfigPaths.FILE_ECONOMY))
			JsonFileLoader<SDN_EconomyFile>.JsonSaveFile(SDN_ConfigPaths.FILE_ECONOMY, new SDN_EconomyFile());

		if (!FileExist(SDN_ConfigPaths.FILE_RULES))
			JsonFileLoader<SDN_RulesFile>.JsonSaveFile(SDN_ConfigPaths.FILE_RULES, new SDN_RulesFile());

		if (!FileExist(SDN_ConfigPaths.FILE_ADMIN))
			JsonFileLoader<SDN_AdminFile>.JsonSaveFile(SDN_ConfigPaths.FILE_ADMIN, new SDN_AdminFile());
	}

	protected SDN_CurrencyFile BuildDefaultCurrency()
	{
		SDN_CurrencyFile currency = new SDN_CurrencyFile();

		SDN_CurrencyDenomination d500 = new SDN_CurrencyDenomination();
		d500.ClassName = "MoneyRuble500";
		d500.Value = 500;
		currency.Denominations.Insert(d500);

		SDN_CurrencyDenomination d100 = new SDN_CurrencyDenomination();
		d100.ClassName = "MoneyRuble100";
		d100.Value = 100;
		currency.Denominations.Insert(d100);

		SDN_CurrencyDenomination d50 = new SDN_CurrencyDenomination();
		d50.ClassName = "MoneyRuble50";
		d50.Value = 50;
		currency.Denominations.Insert(d50);

		SDN_CurrencyDenomination d25 = new SDN_CurrencyDenomination();
		d25.ClassName = "MoneyRuble25";
		d25.Value = 25;
		currency.Denominations.Insert(d25);

		SDN_CurrencyDenomination d10 = new SDN_CurrencyDenomination();
		d10.ClassName = "MoneyRuble10";
		d10.Value = 10;
		currency.Denominations.Insert(d10);

		SDN_CurrencyDenomination d5 = new SDN_CurrencyDenomination();
		d5.ClassName = "MoneyRuble5";
		d5.Value = 5;
		currency.Denominations.Insert(d5);

		SDN_CurrencyDenomination d1 = new SDN_CurrencyDenomination();
		d1.ClassName = "MoneyRuble1";
		d1.Value = 1;
		currency.Denominations.Insert(d1);

		return currency;
	}

	protected SDN_SpawnPointsFile BuildDefaultSpawnPoints()
	{
		SDN_SpawnPointsFile file = new SDN_SpawnPointsFile();

		file.SpawnPoints.Insert(BuildSpawnPoint(1, "6063.0 0.0 1932.0", "0 0 0"));
		file.SpawnPoints.Insert(BuildSpawnPoint(2, "5934.0 0.0 2171.0", "0 0 0"));
		file.SpawnPoints.Insert(BuildSpawnPoint(3, "6200.0 0.0 2242.0", "0 0 0"));
		file.SpawnPoints.Insert(BuildSpawnPoint(4, "8748.0 0.0 2357.0", "0 0 0"));
		file.SpawnPoints.Insert(BuildSpawnPoint(5, "11831.0 0.0 3400.0", "0 0 0"));
		file.SpawnPoints.Insert(BuildSpawnPoint(6, "10709.0 0.0 9062.0", "0 0 0"));

		return file;
	}

	protected SDN_SpawnPoint BuildSpawnPoint(int id, string position, string orientation)
	{
		SDN_SpawnPoint point = new SDN_SpawnPoint();
		point.Id = id;
		point.Position = position;
		point.Orientation = orientation;
		return point;
	}

	protected SDN_TradersFile BuildDefaultTraders()
	{
		SDN_TradersFile file = new SDN_TradersFile();

		SDN_TraderDef merchant = new SDN_TraderDef();
		merchant.Id = 1;
		merchant.Name = "Mercador Ambulante";
		merchant.Type = "mercador";
		merchant.MapHint = 2;
		merchant.Items.Insert(BuildItemRule("BakedBeansCan", 25, 200, 1, 1, 50));
		merchant.Items.Insert(BuildItemRule("Rice", 30, 200, 1, 1, 50));
		merchant.Items.Insert(BuildItemRule("WaterBottle", 40, 100, 1, 1, 50));
		merchant.Items.Insert(BuildItemRule("CombatBoots_Brown", 150, 50, 1, 1, 50));
		merchant.Items.Insert(BuildItemRule("TacticalBaconCan", 45, 150, 1, 1, 50));
		file.Traders.Insert(merchant);

		SDN_TraderDef collector = new SDN_TraderDef();
		collector.Id = 2;
		collector.Name = "Colecionador";
		collector.Type = "colecionador";
		collector.MapHint = 2;
		collector.Items.Insert(BuildItemRule("BlindFolder", 300, 20, 0, 1, 80));
		collector.Items.Insert(BuildItemRule("SmallProtectorCase", 600, 10, 1, 1, 50));
		collector.Items.Insert(BuildItemRule("GasStoveSmall", 500, 15, 1, 1, 50));
		file.Traders.Insert(collector);

		SDN_TraderDef gunsmith = new SDN_TraderDef();
		gunsmith.Id = 3;
		gunsmith.Name = "Armamenteiro";
		gunsmith.Type = "armamenteiro";
		gunsmith.MapHint = 3;
		gunsmith.Items.Insert(BuildItemRule("Ammo_762x39", 120, 300, 1, 0, 50));
		gunsmith.Items.Insert(BuildItemRule("Ammo_556x45", 110, 300, 1, 0, 50));
		gunsmith.Items.Insert(BuildItemRule("Mag_STANAG_30Rnd", 90, 100, 1, 1, 50));
		gunsmith.Items.Insert(BuildItemRule("Mag_AKM_30Rnd", 90, 100, 1, 1, 50));
		gunsmith.Items.Insert(BuildItemRule("AmmoBox_9x19_25rnd", 150, 200, 1, 0, 50));
		file.Traders.Insert(gunsmith);

		SDN_TraderDef medic = new SDN_TraderDef();
		medic.Id = 4;
		medic.Name = "Medico";
		medic.Type = "medico";
		medic.MapHint = 2;
		medic.Items.Insert(BuildItemRule("BandageDressing", 30, 300, 1, 1, 50));
		medic.Items.Insert(BuildItemRule("TetracyclineAntibiotics", 200, 80, 1, 1, 50));
		medic.Items.Insert(BuildItemRule("PainkillerTablets", 120, 100, 1, 1, 50));
		medic.Items.Insert(BuildItemRule("BloodBagIV", 800, 30, 1, 1, 50));
		medic.Items.Insert(BuildItemRule("SalineBagIV", 400, 50, 1, 1, 50));
		file.Traders.Insert(medic);

		SDN_TraderDef mechanic = new SDN_TraderDef();
		mechanic.Id = 5;
		mechanic.Name = "Mecanico";
		mechanic.Type = "mecanico";
		mechanic.MapHint = 1;
		mechanic.Items.Insert(BuildItemRule("CanisterGasoline", 500, 40, 1, 1, 50));
		mechanic.Items.Insert(BuildItemRule("CarBattery", 700, 25, 1, 1, 50));
		mechanic.Items.Insert(BuildItemRule("CarRadiator", 900, 20, 1, 1, 50));
		mechanic.Items.Insert(BuildItemRule("Wheel", 600, 30, 1, 1, 50));
		mechanic.Items.Insert(BuildItemRule("SparkPlug", 300, 40, 1, 1, 50));
		file.Traders.Insert(mechanic);

		SDN_TraderDef smuggler = new SDN_TraderDef();
		smuggler.Id = 6;
		smuggler.Name = "Contrabandista";
		smuggler.Type = "contrabandista";
		smuggler.MapHint = 0;
		smuggler.Items.Insert(BuildItemRule("HuntingBag", 1200, 10, 1, 1, 50));
		smuggler.Items.Insert(BuildItemRule("NVGoggles", 8000, 5, 1, 1, 50));
		smuggler.Items.Insert(BuildItemRule("TacticalHelmet", 3500, 8, 1, 1, 50));
		smuggler.Items.Insert(BuildItemRule("PlateCarrierVest", 4000, 8, 1, 1, 50));
		file.Traders.Insert(smuggler);

		return file;
	}

	protected SDN_TradeItemRule BuildItemRule(string className, int basePrice, int initialStock, int canBuy, int canSell, int sellPricePercent)
	{
		SDN_TradeItemRule rule = new SDN_TradeItemRule();
		rule.ClassName = className;
		rule.BasePrice = basePrice;
		rule.InitialStock = initialStock;
		rule.CanBuy = canBuy;
		rule.CanSell = canSell;
		rule.SellPricePercent = sellPricePercent;
		return rule;
	}

	void LoadAllConfigs()
	{
		m_TraderById.Clear();

		JsonFileLoader<SDN_CurrencyFile>.JsonLoadFile(SDN_ConfigPaths.FILE_CURRENCY, m_Currency);
		JsonFileLoader<SDN_SpawnPointsFile>.JsonLoadFile(SDN_ConfigPaths.FILE_SPAWN_POINTS, m_SpawnPoints);
		JsonFileLoader<SDN_TradersFile>.JsonLoadFile(SDN_ConfigPaths.FILE_TRADERS, m_Traders);
		JsonFileLoader<SDN_EconomyFile>.JsonLoadFile(SDN_ConfigPaths.FILE_ECONOMY, m_Economy);
		JsonFileLoader<SDN_RulesFile>.JsonLoadFile(SDN_ConfigPaths.FILE_RULES, m_Rules);
		JsonFileLoader<SDN_AdminFile>.JsonLoadFile(SDN_ConfigPaths.FILE_ADMIN, m_Admin);

		if (!m_Traders) m_Traders = new SDN_TradersFile();
		if (!m_Currency) m_Currency = BuildDefaultCurrency();
		if (!m_Rules) m_Rules = new SDN_RulesFile();
		if (!m_Economy) m_Economy = new SDN_EconomyFile();
		if (!m_Admin) m_Admin = new SDN_AdminFile();

		foreach (SDN_TraderDef trader : m_Traders.Traders)
		{
			if (!trader || trader.Id < 0) continue;
			m_TraderById.Set(trader.Id, trader);
		}
	}

	protected void LoadState()
	{
		m_Stock.Clear();

		foreach (SDN_TraderDef trader : m_Traders.Traders)
		{
			ref map<string, int> stocks = new map<string, int>();
			foreach (SDN_TradeItemRule rule : trader.Items)
				stocks.Set(rule.ClassName, rule.InitialStock);
			m_Stock.Set(trader.Id, stocks);
		}

		if (!FileExist(SDN_ConfigPaths.FILE_STATE))
		{
			SaveState();
			return;
		}

		SDN_StateFile state = new SDN_StateFile();
		JsonFileLoader<SDN_StateFile>.JsonLoadFile(SDN_ConfigPaths.FILE_STATE, state);
		if (!state || !state.Traders) return;

		foreach (SDN_TraderState traderState : state.Traders)
		{
			ref map<string, int> stocks = m_Stock.Get(traderState.TraderId);
			if (!stocks) continue;

			foreach (SDN_StockEntry entry : traderState.Items)
			{
				if (!entry || entry.ClassName == "") continue;
				stocks.Set(entry.ClassName, entry.Stock);
			}
		}
	}

	protected void SaveState()
	{
		SDN_StateFile state = new SDN_StateFile();

		for (int i = 0; i < m_Stock.Count(); i++)
		{
			int traderId = m_Stock.GetKey(i);
			ref map<string, int> stocks = m_Stock.GetElement(i);
			if (!stocks) continue;

			SDN_TraderState traderState = new SDN_TraderState();
			traderState.TraderId = traderId;

			for (int j = 0; j < stocks.Count(); j++)
			{
				SDN_StockEntry entry = new SDN_StockEntry();
				entry.ClassName = stocks.GetKey(j);
				entry.Stock = stocks.GetElement(j);
				traderState.Items.Insert(entry);
			}
			state.Traders.Insert(traderState);
		}

		JsonFileLoader<SDN_StateFile>.JsonSaveFile(SDN_ConfigPaths.FILE_STATE, state);
	}

	protected void SpawnTraders()
	{
		if (!m_SpawnPoints) return;

		foreach (SDN_SpawnPoint point : m_SpawnPoints.SpawnPoints)
		{
			if (!point || !m_TraderById.Contains(point.Id)) continue;
			SpawnTrader(point);
		}
	}

	protected void SpawnTrader(SDN_SpawnPoint point)
	{
		RemoveTrader(point.Id);

		vector position = vector.FromString(point.Position);
		SDN_TraderNPC npc = SDN_TraderNPC.Cast(GetGame().CreateObjectEx("SDN_TraderNPC", position, ECE_TRACE | ECE_UPDATEPATHGRAPH | ECE_CREATEPHYSICS));
		if (!npc)
		{
			Log("ERRO: falha ao criar NPC do trader " + point.Id.ToString());
			return;
		}

		npc.SetSDNTraderId(point.Id);
		npc.SetOrientation(vector.FromString(point.Orientation));
		ApplyGear(npc, point);
		m_Npcs.Set(point.Id, npc);
		Log("NPC do trader " + point.Id.ToString() + " criado em " + position.ToString());
	}

	protected void ApplyGear(SDN_TraderNPC npc, SDN_SpawnPoint point)
	{
		if (!point.Gear) return;

		foreach (string className : point.Gear)
		{
			if (className == "") continue;

			EntityAI equipped = npc.GetInventory().CreateAttachment(className);
			if (!equipped) Log("AVISO: falha ao vestir " + className + " no trader " + point.Id.ToString());
		}
	}

	protected void RemoveTrader(int id)
	{
		SDN_TraderNPC existing = m_Npcs.Get(id);
		if (existing) GetGame().ObjectDelete(existing);
		m_Npcs.Remove(id);
	}

	void RespawnTraders()
	{
		LoadAllConfigs();
		SpawnTraders();
		Log("NPCs recriados por comando admin.");
	}

	protected void ScheduleRestock()
	{
		if (!m_Economy || m_Economy.RestockEnabled == 0) return;
		if (m_Economy.RestockIntervalMinutes <= 0) return;

		int intervalMs = m_Economy.RestockIntervalMinutes * 60000;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.RestockTick, intervalMs, true);
	}

	void RestockTick()
	{
		foreach (SDN_TraderDef trader : m_Traders.Traders)
		{
			ref map<string, int> stocks = m_Stock.Get(trader.Id);
			if (!stocks) continue;

			foreach (SDN_TradeItemRule rule : trader.Items)
				stocks.Set(rule.ClassName, rule.InitialStock);
		}

		SaveState();
		Log("Reposicao de estoque executada.");
	}

	void ReloadConfigs()
	{
		LoadAllConfigs();
		SpawnTraders();
		Log("Configuracoes recarregadas por comando admin.");
	}

	void SDN_CatalogRequest(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (!GetGame().IsServer() || !sender) return;

		Param1<int> data;
		if (!ctx.Read(data)) return;

		PlayerBase player = GetPlayerByIdentity(sender);
		if (!player) return;

		SDN_TraderNPC npc = m_Npcs.Get(data.param1);
		if (!npc) return;

		if (vector.Distance(player.GetPosition(), npc.GetPosition()) > GetMaxDistance()) return;

		SendCatalog(player, data.param1);
	}

	protected void SendCatalog(PlayerBase player, int traderId)
	{
		SDN_TraderDef trader = m_TraderById.Get(traderId);
		if (!trader) return;

		SDN_Catalog catalog = new SDN_Catalog();
		catalog.TraderId = traderId;
		catalog.TraderName = trader.Name;
		catalog.PlayerMoney = SDN_MoneyHelper.GetPlayerMoney(player, m_Currency);
		catalog.MaxQuantity = GetMaxQuantity();

		foreach (SDN_TradeItemRule rule : trader.Items)
		{
			SDN_CatalogItem entry = BuildCatalogEntry(rule, traderId);
			if (entry) catalog.Items.Insert(entry);
		}

		GetRPCManager().SendRPC(SDN_TradeConstants.RPC_ID, "SDN_CatalogResponse", new Param1<ref SDN_Catalog>(catalog), true, player.GetIdentity());
	}

	protected SDN_CatalogItem BuildCatalogEntry(SDN_TradeItemRule rule, int traderId)
	{
		if (!rule) return null;

		SDN_CatalogItem entry = new SDN_CatalogItem();
		entry.ClassName = rule.ClassName;
		entry.DisplayName = GetDisplayName(rule.ClassName);

		int stock = GetStock(traderId, rule.ClassName);
		float factor = GetScarcityFactor(rule, stock);

		entry.Price = Math.Round(rule.BasePrice * factor);
		entry.SellPrice = Math.Round(rule.BasePrice * GetSellPricePercent(rule) / 100.0 * factor);
		entry.Stock = stock;
		entry.CanBuy = rule.CanBuy;
		entry.CanSell = rule.CanSell;
		return entry;
	}

	protected string GetDisplayName(string className)
	{
		string displayName = "";
		GetGame().ConfigGetText("CfgVehicles " + className + " displayName", displayName);
		if (displayName == "") GetGame().ConfigGetText("CfgMagazines " + className + " displayName", displayName);
		if (displayName == "") return className;
		return displayName;
	}

	protected float GetScarcityFactor(SDN_TradeItemRule rule, int stock)
	{
		int referenceStock = rule.InitialStock;
		if (referenceStock <= 0) referenceStock = 1;

		float ratio = stock / referenceStock;
		float factor = 1.0 + (1.0 - ratio) * m_Economy.ScarcitySensitivity;

		if (factor < m_Economy.MinPriceFactor) factor = m_Economy.MinPriceFactor;
		if (factor > m_Economy.MaxPriceFactor) factor = m_Economy.MaxPriceFactor;
		return factor;
	}

	protected int GetSellPricePercent(SDN_TradeItemRule rule)
	{
		if (rule.SellPricePercent > 0) return rule.SellPricePercent;
		return m_Rules.SellPricePercent;
	}

	void SDN_TradeRequest(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (!GetGame().IsServer() || !sender) return;

		Param1<ref SDN_TradeRequestPayload> data;
		if (!ctx.Read(data) || !data.param1) return;

		PlayerBase player = GetPlayerByIdentity(sender);
		if (!player) return;

		SDN_TradeRequestPayload payload = data.param1;
		string failReason = "";

		if (!ValidateTrade(player, payload, failReason))
		{
			RespondTradeResult(player, payload, false, failReason);
			return;
		}

		if (payload.Mode == SDN_TradeConstants.TRADE_MODE_BUY) ExecuteBuy(player, payload);
		else ExecuteSell(player, payload);
	}

	protected bool ValidateTrade(PlayerBase player, SDN_TradeRequestPayload payload, out string failReason)
	{
		SDN_TraderNPC npc = m_Npcs.Get(payload.TraderId);
		SDN_TraderDef trader = m_TraderById.Get(payload.TraderId);

		if (!npc || !trader)
		{
			failReason = "Trader indisponivel.";
			return false;
		}

		if (vector.Distance(player.GetPosition(), npc.GetPosition()) > GetMaxDistance())
		{
			failReason = "Voce esta longe do trader.";
			return false;
		}

		if (payload.Quantity <= 0 || payload.Quantity > GetMaxQuantity())
		{
			failReason = "Quantidade invalida.";
			return false;
		}

		SDN_TradeItemRule rule = GetRule(trader, payload.ClassName);
		if (!rule)
		{
			failReason = "Item nao aceito.";
			return false;
		}

		if (!IsTradeAllowed(rule, payload, player, failReason)) return false;
		if (!IsCooldownValid(player, failReason)) return false;
		return true;
	}

	protected bool IsTradeAllowed(SDN_TradeItemRule rule, SDN_TradeRequestPayload payload, PlayerBase player, out string failReason)
	{
		if (payload.Mode == SDN_TradeConstants.TRADE_MODE_BUY)
		{
			if (rule.CanBuy != 1)
			{
				failReason = "Item nao esta a venda.";
				return false;
			}
			if (GetStock(payload.TraderId, payload.ClassName) < payload.Quantity)
			{
				failReason = "Estoque insuficiente.";
				return false;
			}
			return true;
		}

		if (rule.CanSell != 1)
		{
			failReason = "Trader nao aceita este item.";
			return false;
		}
		if (SDN_MoneyHelper.CountItems(player, payload.ClassName) < payload.Quantity)
		{
			failReason = "Voce nao possui os itens.";
			return false;
		}
		return true;
	}

	protected bool IsCooldownValid(PlayerBase player, out string failReason)
	{
		if (m_Rules.TradeCooldownSeconds <= 0) return true;

		if (!player.GetIdentity()) return false;

		string plainId = player.GetIdentity().GetPlainId();
		int now = (int)(GetGame().GetTime() / 1000);
		int lastTrade = m_LastTradeTime.Get(plainId, 0);

		if (lastTrade > 0 && now - lastTrade < m_Rules.TradeCooldownSeconds)
		{
			failReason = "Aguarde o intervalo entre negocios.";
			return false;
		}
		return true;
	}

	protected void RegisterTradeTime(PlayerBase player)
	{
		if (m_Rules.TradeCooldownSeconds <= 0) return;
		if (!player.GetIdentity()) return;
		m_LastTradeTime.Set(player.GetIdentity().GetPlainId(), (int)(GetGame().GetTime() / 1000));
	}

	protected void ExecuteBuy(PlayerBase player, SDN_TradeRequestPayload payload)
	{
		SDN_TraderDef trader = m_TraderById.Get(payload.TraderId);
		SDN_TradeItemRule rule = GetRule(trader, payload.ClassName);
		int unitPrice = GetBuyPrice(rule, payload.TraderId);
		int total = unitPrice * payload.Quantity;

		if (SDN_MoneyHelper.GetPlayerMoney(player, m_Currency) < total)
		{
			RespondTradeResult(player, payload, false, "Saldo insuficiente.");
			return;
		}

		if (!SDN_MoneyHelper.TakeMoney(player, m_Currency, total))
		{
			RespondTradeResult(player, payload, false, "Falha ao coletar o dinheiro.");
			return;
		}

		if (!SDN_MoneyHelper.CreateItems(player, payload.ClassName, payload.Quantity))
		{
			SDN_MoneyHelper.GiveMoney(player, m_Currency, total);
			RespondTradeResult(player, payload, false, "Sem espaco no inventario.");
			return;
		}

		SetStock(payload.TraderId, payload.ClassName, GetStock(payload.TraderId, payload.ClassName) - payload.Quantity);
		RegisterTradeTime(player);
		SaveState();
		LogTrade("BUY", player, payload.ClassName, payload.Quantity, total);
		RespondTradeResult(player, payload, true, "Compra concluida.");
	}

	protected void ExecuteSell(PlayerBase player, SDN_TradeRequestPayload payload)
	{
		SDN_TraderDef trader = m_TraderById.Get(payload.TraderId);
		SDN_TradeItemRule rule = GetRule(trader, payload.ClassName);
		int unitPrice = GetSellPrice(rule, payload.TraderId);
		int total = unitPrice * payload.Quantity;

		if (!SDN_MoneyHelper.RemoveItems(player, payload.ClassName, payload.Quantity))
		{
			RespondTradeResult(player, payload, false, "Voce nao possui os itens.");
			return;
		}

		if (!SDN_MoneyHelper.GiveMoney(player, m_Currency, total))
			Log("AVISO: troco incompleto para " + player.GetIdentity().GetName());

		int stock = GetStock(payload.TraderId, payload.ClassName);
		int cap = GetStockCap(rule);
		if (stock + payload.Quantity < cap) stock += payload.Quantity;
		else stock = cap;

		SetStock(payload.TraderId, payload.ClassName, stock);
		RegisterTradeTime(player);
		SaveState();
		LogTrade("SELL", player, payload.ClassName, payload.Quantity, total);
		RespondTradeResult(player, payload, true, "Venda concluida.");
	}

	protected void RespondTradeResult(PlayerBase player, SDN_TradeRequestPayload payload, bool success, string message)
	{
		SDN_TradeResult result = new SDN_TradeResult();
		if (success) result.Success = 1;
		else result.Success = 0;
		result.Message = message;
		result.TraderId = payload.TraderId;
		result.ClassName = payload.ClassName;
		result.PlayerMoney = SDN_MoneyHelper.GetPlayerMoney(player, m_Currency);
		result.Stock = GetStock(payload.TraderId, payload.ClassName);

		GetRPCManager().SendRPC(SDN_TradeConstants.RPC_ID, "SDN_TradeResponse", new Param1<ref SDN_TradeResult>(result), true, player.GetIdentity());
		SendCatalog(player, payload.TraderId);
	}

	protected int GetBuyPrice(SDN_TradeItemRule rule, int traderId)
	{
		if (!rule) return 0;
		float factor = GetScarcityFactor(rule, GetStock(traderId, rule.ClassName));
		return Math.Round(rule.BasePrice * factor);
	}

	protected int GetSellPrice(SDN_TradeItemRule rule, int traderId)
	{
		if (!rule) return 0;
		float factor = GetScarcityFactor(rule, GetStock(traderId, rule.ClassName));
		return Math.Round(rule.BasePrice * GetSellPricePercent(rule) / 100.0 * factor);
	}

	protected int GetStockCap(SDN_TradeItemRule rule)
	{
		int baseStock = rule.InitialStock;
		if (baseStock < 1) baseStock = 1;
		return baseStock * m_Rules.MaxStockMultiplier;
	}

	protected SDN_TradeItemRule GetRule(SDN_TraderDef trader, string className)
	{
		if (!trader) return null;

		foreach (SDN_TradeItemRule rule : trader.Items)
		{
			if (rule && rule.ClassName == className) return rule;
		}
		return null;
	}

	protected int GetStock(int traderId, string className)
	{
		ref map<string, int> stocks = m_Stock.Get(traderId);
		if (!stocks) return 0;
		return stocks.Get(className, 0);
	}

	protected void SetStock(int traderId, string className, int stock)
	{
		ref map<string, int> stocks = m_Stock.Get(traderId);
		if (!stocks) return;
		stocks.Set(className, stock);
	}

	protected int GetMaxDistance()
	{
		if (m_Rules.MaxTradeDistance > 0) return m_Rules.MaxTradeDistance;
		return 3;
	}

	protected int GetMaxQuantity()
	{
		if (m_Rules.MaxTradeQuantity > 0) return m_Rules.MaxTradeQuantity;
		return 10;
	}

	protected PlayerBase GetPlayerByIdentity(PlayerIdentity identity)
	{
		int low = 0;
		int high = 0;
		GetGame().GetPlayerNetworkIDByIdentityID(identity.GetPlayerId(), low, high);
		return PlayerBase.Cast(GetGame().GetObjectByNetworkId(low, high));
	}

	void OnChatCommand(string fromName, string text)
	{
		if (!m_Admin || m_Admin.CommandsEnabled == 0) return;

		string prefix = m_Admin.ChatPrefix;
		if (prefix == "") prefix = "!sdn";
		if (text.Length() <= prefix.Length()) return;
		if (text.Substring(0, prefix.Length()) != prefix) return;

		PlayerBase player = FindPlayerByName(fromName);
		if (!player) return;
		if (!IsAdmin(player.GetIdentity()))
		{
			Notify(player, "SDN Trader", "Voce nao tem permissao de admin.");
			return;
		}

		ExecuteAdminCommand(player, text.Substring(prefix.Length(), text.Length() - prefix.Length()));
	}

	protected void ExecuteAdminCommand(PlayerBase player, string command)
	{
		string action = command;
		action.ToLower();

		if (action == " reload")
		{
			ReloadConfigs();
			Notify(player, "SDN Trader", "Configuracoes recarregadas.");
			return;
		}

		if (action == " respawn")
		{
			RespawnTraders();
			Notify(player, "SDN Trader", "NPCs recriados.");
			return;
		}

		if (action == " restock")
		{
			RestockTick();
			Notify(player, "SDN Trader", "Estoque reposto.");
			return;
		}

		if (action == " state")
		{
			SendStateReport(player);
			return;
		}

		Notify(player, "SDN Trader", "Comandos: reload, respawn, restock, state");
	}

	protected void SendStateReport(PlayerBase player)
	{
		int traders = m_Traders.Traders.Count();
		int items = 0;

		for (int i = 0; i < m_Stock.Count(); i++)
		{
			ref map<string, int> stocks = m_Stock.GetElement(i);
			if (stocks) items += stocks.Count();
		}

		Notify(player, "SDN Trader", "Traders ativos: " + traders.ToString() + " / Itens: " + items.ToString());
	}

	protected PlayerBase FindPlayerByName(string name)
	{
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (!player || !player.GetIdentity()) continue;
			if (player.GetIdentity().GetName() == name) return player;
		}
		return null;
	}

	protected bool IsAdmin(PlayerIdentity identity)
	{
		if (!identity || !m_Admin || !m_Admin.AdminSteamIds) return false;

		string plainId = identity.GetPlainId();
		foreach (string adminId : m_Admin.AdminSteamIds)
		{
			if (adminId == plainId) return true;
		}
		return false;
	}

	protected void Notify(PlayerBase player, string title, string text)
	{
		if (!player || !player.GetIdentity()) return;
		NotificationSystem.SendNotificationToPlayerIdentityExtended(player.GetIdentity(), 5, title, text, "");
	}

	protected void LogTrade(string operation, PlayerBase player, string className, int quantity, int total)
	{
		string playerInfo = player.GetIdentity().GetName() + " (" + player.GetIdentity().GetPlainId() + ")";
		Log(operation + "|" + playerInfo + "|" + className + "|qtd=" + quantity.ToString() + "|total=" + total.ToString());
	}

	protected void RotateLogIfNeeded()
	{
		int year = 0;
		int month = 0;
		int day = 0;
		GetYearMonthDay(year, month, day);

		string today = year.ToString(4) + "-" + month.ToString(2) + "-" + day.ToString(2);
		if (today == m_LogDate) return;

		if (m_LogDate != "" && FileExist(SDN_ConfigPaths.LOG_FILE))
		{
			string archive = SDN_ConfigPaths.LOG_ROOT + "SDN_DynamicTrader_" + m_LogDate + ".log";
			CopyFile(SDN_ConfigPaths.LOG_FILE, archive);
		}

		m_LogDate = today;
	}

	void Log(string message)
	{
		RotateLogIfNeeded();

		int hour = 0;
		int minute = 0;
		int second = 0;
		GetHourMinuteSecond(hour, minute, second);

		FileHandle handle = OpenFile(SDN_ConfigPaths.LOG_FILE, FileMode.APPEND);
		if (handle == 0) return;

		FPrintln(handle, "[" + m_LogDate + " " + hour.ToString(2) + ":" + minute.ToString(2) + ":" + second.ToString(2) + "] " + message);
		CloseFile(handle);
	}
}
