class SDN_MoneyHelper
{
	static int GetItemQuantity(ItemBase item)
	{
		if (!item || !item.HasQuantity()) return 1;
		return (int) item.GetQuantity();
	}

	static int GetPlayerMoney(PlayerBase player, SDN_CurrencyFile currency)
	{
		if (!player || !currency || !currency.Denominations) return 0;

		int total = 0;
		array<EntityAI> items = new array<EntityAI>();
		player.GetInventory().EnumerateInventory(InventoryTraversalType.INORDER, items);

		foreach (EntityAI entity : items)
		{
			ItemBase item = ItemBase.Cast(entity);
			if (!item) continue;

			int value = GetDenominationValue(currency, item.GetType());
			if (value <= 0) continue;

			total += value * GetItemQuantity(item);
		}
		return total;
	}

	static int GetDenominationValue(SDN_CurrencyFile currency, string className)
	{
		foreach (SDN_CurrencyDenomination denom : currency.Denominations)
		{
			if (denom && denom.ClassName == className) return denom.Value;
		}
		return 0;
	}

	static int CountItems(PlayerBase player, string className)
	{
		if (!player) return 0;

		int total = 0;
		array<EntityAI> items = new array<EntityAI>();
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

		foreach (EntityAI entity : items)
		{
			ItemBase item = ItemBase.Cast(entity);
			if (!item || item.GetType() != className) continue;
			total += GetItemQuantity(item);
		}
		return total;
	}

	static bool RemoveItems(PlayerBase player, string className, int quantity)
	{
		if (!player || className == "" || quantity <= 0) return false;
		if (CountItems(player, className) < quantity) return false;

		int remaining = quantity;
		array<EntityAI> items = new array<EntityAI>();
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

		foreach (EntityAI entity : items)
		{
			if (remaining <= 0) break;

			ItemBase item = ItemBase.Cast(entity);
			if (!item || item.GetType() != className) continue;

			int quantityInStack = GetItemQuantity(item);
			int take = quantityInStack;
			if (take > remaining) take = remaining;

			remaining -= take;
			if (take >= quantityInStack) GetGame().ObjectDelete(item);
			else item.SetQuantity(quantityInStack - take);
		}
		return remaining <= 0;
	}

	static ItemBase CreateItem(PlayerBase player, string className, int quantity)
	{
		if (!player || className == "") return null;

		EntityAI created = player.GetInventory().CreateInInventory(className);
		if (!created) created = player.GetHumanInventory().CreateInHands(className);
		if (!created) created = GetGame().CreateObjectEx(className, player.GetPosition(), ECE_PLACE_ON_SURFACE);

		ItemBase item = ItemBase.Cast(created);
		if (!item) return null;

		int maxQuantity = item.GetQuantityMax();
		if (item.HasQuantity() && maxQuantity > 0 && quantity > 0)
		{
			int target = quantity;
			if (target > maxQuantity) target = maxQuantity;
			item.SetQuantity(target);
		}
		return item;
	}

	static bool CreateItems(PlayerBase player, string className, int quantity)
	{
		if (!player || className == "" || quantity <= 0) return false;

		int remaining = quantity;
		while (remaining > 0)
		{
			ItemBase item = CreateItem(player, className, remaining);
			if (!item) return false;

			int got = GetItemQuantity(item);
			if (got < 1) got = 1;
			remaining -= got;
		}
		return remaining <= 0;
	}

	static bool GiveMoney(PlayerBase player, SDN_CurrencyFile currency, int amount)
	{
		if (!player || !currency || amount <= 0) return true;

		int remaining = amount;
		for (int i = currency.Denominations.Count() - 1; i >= 0; i--)
		{
			if (remaining <= 0) break;

			SDN_CurrencyDenomination denom = currency.Denominations.Get(i);
			if (!denom || denom.Value <= 0 || denom.Value > remaining) continue;

			int units = remaining / denom.Value;
			remaining -= units * denom.Value;
			for (int u = 0; u < units; u++) CreateItem(player, denom.ClassName, 1);
		}
		return remaining <= 0;
	}

	static bool TakeMoney(PlayerBase player, SDN_CurrencyFile currency, int amount)
	{
		if (!player || !currency || amount <= 0) return false;
		if (GetPlayerMoney(player, currency) < amount) return false;

		int remaining = amount;
		int taken = 0;
		for (int i = currency.Denominations.Count() - 1; i >= 0; i--)
		{
			if (remaining <= 0) break;

			SDN_CurrencyDenomination denom = currency.Denominations.Get(i);
			if (!denom || denom.Value <= 0) continue;

			int units = (remaining + denom.Value - 1) / denom.Value;
			int removed = RemoveDenominationUnits(player, denom, units);
			taken += removed * denom.Value;
			remaining -= removed * denom.Value;
		}

		if (remaining > 0) return false;
		if (taken > amount) GiveMoney(player, currency, taken - amount);
		return true;
	}

	static int RemoveDenominationUnits(PlayerBase player, SDN_CurrencyDenomination denom, int units)
	{
		if (!player || !denom || units <= 0) return 0;

		int removed = 0;
		array<EntityAI> items = new array<EntityAI>();
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

		foreach (EntityAI entity : items)
		{
			if (removed >= units) break;

			ItemBase item = ItemBase.Cast(entity);
			if (!item || item.GetType() != denom.ClassName) continue;

			int quantityInStack = GetItemQuantity(item);
			int take = quantityInStack;
			if (take > units - removed) take = units - removed;

			removed += take;
			if (take >= quantityInStack) GetGame().ObjectDelete(item);
			else item.SetQuantity(quantityInStack - take);
		}
		return removed;
	}
}
