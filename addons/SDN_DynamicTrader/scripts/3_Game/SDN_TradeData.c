class SDN_TradeConstants
{
	static const string RPC_ID = "SDN_DynamicTrader";
	static const int TRADE_MODE_BUY = 0;
	static const int TRADE_MODE_SELL = 1;
}

class SDN_CurrencyDenomination
{
	string ClassName = "";
	int Value = 1;
}

class SDN_CurrencyFile
{
	string Name = "RUB";
	ref array<ref SDN_CurrencyDenomination> Denominations;

	void SDN_CurrencyFile()
	{
		Denominations = new array<ref SDN_CurrencyDenomination>();
	}
}

class SDN_TradeItemRule
{
	string ClassName = "";
	int BasePrice = 100;
	int InitialStock = 0;
	int CanBuy = 1;
	int CanSell = 1;
	int SellPricePercent = 0;
}

class SDN_TraderDef
{
	int Id = -1;
	string Name = "";
	string Type = "";
	int MapHint = 0;
	ref array<ref SDN_TradeItemRule> Items;

	void SDN_TraderDef()
	{
		Items = new array<ref SDN_TradeItemRule>();
	}
}

class SDN_TradersFile
{
	ref array<ref SDN_TraderDef> Traders;

	void SDN_TradersFile()
	{
		Traders = new array<ref SDN_TraderDef>();
	}
}

class SDN_SpawnPoint
{
	int Id = -1;
	string Position = "0 0 0";
	string Orientation = "0 0 0";
	ref array<string> Gear;

	void SDN_SpawnPoint()
	{
		Gear = new array<string>();
	}
}

class SDN_SpawnPointsFile
{
	ref array<ref SDN_SpawnPoint> SpawnPoints;

	void SDN_SpawnPointsFile()
	{
		SpawnPoints = new array<ref SDN_SpawnPoint>();
	}
}

class SDN_EconomyFile
{
	float MinPriceFactor = 0.5;
	float MaxPriceFactor = 3.0;
	float ScarcitySensitivity = 1.0;
	int RestockEnabled = 1;
	int RestockIntervalMinutes = 60;
}

class SDN_RulesFile
{
	int SellPricePercent = 50;
	int MaxTradeQuantity = 10;
	int MaxTradeDistance = 3;
	int TradeCooldownSeconds = 0;
	int MaxStockMultiplier = 2;
}

class SDN_AdminFile
{
	int CommandsEnabled = 1;
	string ChatPrefix = "!sdn";
	ref array<string> AdminSteamIds;

	void SDN_AdminFile()
	{
		AdminSteamIds = new array<string>();
	}
}

class SDN_StockEntry
{
	string ClassName = "";
	int Stock = 0;
}

class SDN_TraderState
{
	int TraderId = -1;
	ref array<ref SDN_StockEntry> Items;

	void SDN_TraderState()
	{
		Items = new array<ref SDN_StockEntry>();
	}
}

class SDN_StateFile
{
	ref array<ref SDN_TraderState> Traders;

	void SDN_StateFile()
	{
		Traders = new array<ref SDN_TraderState>();
	}
}

class SDN_CatalogItem
{
	string ClassName = "";
	string DisplayName = "";
	int Price = 0;
	int SellPrice = 0;
	int Stock = 0;
	int CanBuy = 0;
	int CanSell = 0;
}

class SDN_Catalog
{
	int TraderId = -1;
	string TraderName = "";
	int PlayerMoney = 0;
	int MaxQuantity = 10;
	ref array<ref SDN_CatalogItem> Items;

	void SDN_Catalog()
	{
		Items = new array<ref SDN_CatalogItem>();
	}
}

class SDN_TradeRequestPayload
{
	int TraderId = -1;
	string ClassName = "";
	int Quantity = 0;
	int Mode = 0;
}

class SDN_TradeResult
{
	int Success = 0;
	string Message = "";
	int TraderId = -1;
	string ClassName = "";
	int PlayerMoney = 0;
	int Stock = 0;
}

class SDN_ConfigPaths
{
	static const string CONFIG_ROOT = "$profile:SDN_MODS/SDN_DynamicTrader/";
	static const string LOG_ROOT = "$profile:SDN_MODS/SDNLOGS/SDN_DynamicTrader/";

	static const string FILE_TRADERS = CONFIG_ROOT + "traders.json";
	static const string FILE_SPAWN_POINTS = CONFIG_ROOT + "spawn_points.json";
	static const string FILE_ECONOMY = CONFIG_ROOT + "economy.json";
	static const string FILE_CURRENCY = CONFIG_ROOT + "currency.json";
	static const string FILE_RULES = CONFIG_ROOT + "rules.json";
	static const string FILE_ADMIN = CONFIG_ROOT + "admin.json";
	static const string FILE_STATE = CONFIG_ROOT + "SDN_state.json";
	static const string LOG_FILE = LOG_ROOT + "SDN_DynamicTrader.log";
}
