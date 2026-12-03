class SDN_TradeItemData
{
	string ClassName = "";
	string DisplayName = "";
	int Available = 0;
	int UnitPrice = 0;
	bool Accepted = true;
}

class SDN_TradeRequest
{
	string ClassName = "";
	int Quantity = 0;
	bool IsBuy = true;
}

class SDN_TradeRowView extends ScriptedWidgetEventHandler
{
	protected PanelWidget m_Root;
	protected TextWidget m_Name;
	protected TextWidget m_Stock;
	protected TextWidget m_Price;
	protected TextWidget m_Qty;
	protected ButtonWidget m_BtnMinus;
	protected ButtonWidget m_BtnPlus;
	protected SDN_TradeItemData m_Data;
	protected SDN_TradeMenuUI m_Menu;
	protected int m_Qty;
	protected int m_BaseColor;
	protected bool m_Hovered;

	void SDN_TradeRowView(SDN_TradeItemData data, SDN_TradeMenuUI menu, Widget parent)
	{
		m_Data = data;
		m_Menu = menu;
		m_Qty = 0;
		m_Hovered = false;
		m_BaseColor = SDN_TradeMenuUI.COLOR_ROW_A;

		if (!m_Data || !m_Menu || !parent) return;

		m_Root = PanelWidget.Cast(GetGame().GetWorkspace().CreateWidgets(SDN_TradeMenuUI.LAYOUT_ROW, parent));
		if (!m_Root) return;

		m_Name = TextWidget.Cast(m_Root.FindAnyWidget("RowName"));
		m_Stock = TextWidget.Cast(m_Root.FindAnyWidget("RowStock"));
		m_Price = TextWidget.Cast(m_Root.FindAnyWidget("RowPrice"));
		m_Qty = TextWidget.Cast(m_Root.FindAnyWidget("RowQty"));
		m_BtnMinus = ButtonWidget.Cast(m_Root.FindAnyWidget("RowMinus"));
		m_BtnPlus = ButtonWidget.Cast(m_Root.FindAnyWidget("RowPlus"));

		m_Root.SetHandler(this);
		Refresh();
	}

	void ~SDN_TradeRowView()
	{
		if (m_Root) m_Root.Unlink();
	}

	void Destroy()
	{
		if (m_Root) m_Root.Unlink();
		m_Root = null;
	}

	void SetBaseColor(int color)
	{
		m_BaseColor = color;
		ApplyBackground();
	}

	void Refresh()
	{
		if (!m_Root || !m_Name) return;

		m_Name.SetText(m_Data.DisplayName);
		m_Price.SetText(SDN_TradeMenuUI.FormatMoney(m_Data.UnitPrice) + " RUB");
		m_Qty.SetText(m_Qty.ToString());
		m_Stock.SetText(GetStockLabel());
		int stockColor = SDN_TradeMenuUI.COLOR_TEXT_MUTED;
		if (!m_Data.Accepted) stockColor = SDN_TradeMenuUI.COLOR_DANGER;
		m_Stock.SetColor(stockColor);
	}

	protected string GetStockLabel()
	{
		if (!m_Data.Accepted) return "n/a";
		return "x" + m_Data.Available.ToString();
	}

	protected void ApplyBackground()
	{
		if (!m_Root) return;

		if (m_Qty > 0) m_Root.SetColor(SDN_TradeMenuUI.COLOR_ROW_SELECTED);
		else if (m_Hovered) m_Root.SetColor(SDN_TradeMenuUI.COLOR_ROW_HOVER);
		else m_Root.SetColor(m_BaseColor);
	}

	protected void ChangeQty(int delta)
	{
		int next = m_Qty + delta;
		int max = GetMaxQty();
		if (next < 0) next = 0;
		if (next > max) next = max;
		if (next == m_Qty) return;

		m_Qty = next;
		Refresh();
		ApplyBackground();
		m_Menu.OnRowChanged();
	}

	protected int GetMaxQty()
	{
		if (!m_Data.Accepted) return 0;
		return m_Data.Available;
	}

	int GetTotal()
	{
		return m_Qty * m_Data.UnitPrice;
	}

	int GetQuantity()
	{
		return m_Qty;
	}

	string GetClassName()
	{
		return m_Data.ClassName;
	}

	protected bool IsInsideRow(Widget w)
	{
		while (w)
		{
			if (w == m_Root) return true;
			w = w.GetParent();
		}
		return false;
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != MouseState.LEFT) return false;
		if (w == m_BtnPlus) { ChangeQty(1); return true; }
		if (w == m_BtnMinus) { ChangeQty(-1); return true; }
		return false;
	}

	override bool OnMouseEnter(Widget w, int x, int y)
	{
		m_Hovered = true;
		ApplyBackground();
		return false;
	}

	override bool OnMouseLeave(Widget w, Widget enterW, int x, int y)
	{
		m_Hovered = IsInsideRow(enterW);
		ApplyBackground();
		return false;
	}
}

class SDN_TradeMenuUI extends UIScriptedMenu
{
	protected static ref SDN_TradeMenuUI s_Instance;

	static const string LAYOUT_MENU = "SDN_DynamicTrader/gui/layouts/SDN_TradeMenu.layout";
	static const string LAYOUT_ROW = "SDN_DynamicTrader/gui/layouts/SDN_TradeItemRow.layout";

	static const int COLOR_WINDOW = 0xFA0E1014;
	static const int COLOR_LIST_BG = 0x80111418;
	static const int COLOR_ROW_A = 0xFF171D22;
	static const int COLOR_ROW_B = 0xFF13171C;
	static const int COLOR_ROW_HOVER = 0x50232C3A;
	static const int COLOR_ROW_SELECTED = 0xFF2A3547;
	static const int COLOR_TAB_ACTIVE = 0xFF232C3A;
	static const int COLOR_TAB_INACTIVE = 0xFF171C23;
	static const int COLOR_BUTTON_NEUTRAL = 0xFF14171B;
	static const int COLOR_CONFIRM = 0xFF2E5C43;
	static const int COLOR_CONFIRM_DISABLED = 0xFF22262E;
	static const int COLOR_ACCENT = 0xFFD4A94E;
	static const int COLOR_ACCENT_HIDDEN = 0x00D4A94E;
	static const int COLOR_TEXT = 0xFFF2EFE6;
	static const int COLOR_TEXT_MUTED = 0xFF8A93A0;
	static const int COLOR_SUCCESS = 0xFF7FC98F;
	static const int COLOR_DANGER = 0xFFD97B6C;

	protected ref array<ref SDN_TradeRowView> m_Rows;
	protected ref array<ref SDN_TradeItemData> m_BuyItems;
	protected ref array<ref SDN_TradeItemData> m_SellItems;

	protected Widget m_Root;
	protected Widget m_Window;
	protected TextWidget m_Title;
	protected TextWidget m_Balance;
	protected TextWidget m_Total;
	protected TextWidget m_Feedback;
	protected ButtonWidget m_BtnClose;
	protected ButtonWidget m_BtnTabBuy;
	protected ButtonWidget m_BtnTabSell;
	protected ButtonWidget m_BtnConfirm;
	protected PanelWidget m_UnderlineBuy;
	protected PanelWidget m_UnderlineSell;
	protected WrapSpacerWidget m_List;

	protected bool m_Initialized;
	protected bool m_IsBuyTab;
	protected int m_PlayerBalance;
	protected int m_MaxQuantity = 10;
	protected int m_FeedbackToken;
	protected int m_TraderId = -1;
	protected string m_TraderName;

	void SDN_TradeMenuUI()
	{
		m_Rows = new array<ref SDN_TradeRowView>();
		m_BuyItems = new array<ref SDN_TradeItemData>();
		m_SellItems = new array<ref SDN_TradeItemData>();
		m_IsBuyTab = true;
	}

	void ~SDN_TradeMenuUI()
	{
		s_Instance = null;
	}

	static SDN_TradeMenuUI GetInstance()
	{
		if (!s_Instance) s_Instance = new SDN_TradeMenuUI();
		return s_Instance;
	}

	override Widget Init()
	{
		if (m_Initialized) return m_Root;

		m_Root = GetGame().GetWorkspace().CreateWidgets(LAYOUT_MENU);
		if (!m_Root) return null;

		BindWidgets();
		ApplyTheme();
		m_Initialized = true;
		return m_Root;
	}

	override void OnShow()
	{
		super.OnShow();
		if (!m_Initialized) return;

		RefreshHeader();
		SelectTab(m_IsBuyTab);
		m_Feedback.SetText("");
	}

	void ApplyCatalog(SDN_Catalog catalog)
	{
		if (!catalog) return;

		m_TraderId = catalog.TraderId;
		m_TraderName = catalog.TraderName;
		m_PlayerBalance = catalog.PlayerMoney;
		m_MaxQuantity = catalog.MaxQuantity;

		CopyFromCatalog(catalog);

		if (GetGame().GetUIManager().GetMenu() != this)
		{
			GetGame().GetUIManager().ShowScriptedMenu(this, NULL);
			return;
		}

		RefreshHeader();
		SelectTab(m_IsBuyTab);
	}

	void OnTradeResult(SDN_TradeResult result)
	{
		if (!result) return;

		m_PlayerBalance = result.PlayerMoney;
		ShowFeedback(result.Message, result.Success == 1);
		RefreshHeader();
	}

	void OnRowChanged()
	{
		UpdateFooter();
	}

	protected void RefreshHeader()
	{
		if (!m_Initialized) return;

		m_Title.SetText("MERCADO  -  " + m_TraderName);
		m_Balance.SetText("SALDO  " + FormatMoney(m_PlayerBalance) + " RUB");
	}

	static string FormatMoney(int value)
	{
		bool negative = value < 0;
		string digits = value.ToString();
		if (negative) digits = digits.Substring(1, digits.Length() - 1);

		string result = "";
		int len = digits.Length();
		for (int i = 0; i < len; i++)
		{
			if (i > 0 && (len - i) % 3 == 0) result += ".";
			result += digits.Substring(i, 1);
		}

		if (negative) result = "-" + result;
		return result;
	}

	protected void BindWidgets()
	{
		m_Window = m_Root.FindAnyWidget("Window");
		m_Title = TextWidget.Cast(m_Root.FindAnyWidget("Title"));
		m_Balance = TextWidget.Cast(m_Root.FindAnyWidget("Balance"));
		m_Total = TextWidget.Cast(m_Root.FindAnyWidget("Total"));
		m_Feedback = TextWidget.Cast(m_Root.FindAnyWidget("Feedback"));
		m_BtnClose = ButtonWidget.Cast(m_Root.FindAnyWidget("Close"));
		m_BtnTabBuy = ButtonWidget.Cast(m_Root.FindAnyWidget("TabBuy"));
		m_BtnTabSell = ButtonWidget.Cast(m_Root.FindAnyWidget("TabSell"));
		m_BtnConfirm = ButtonWidget.Cast(m_Root.FindAnyWidget("Confirm"));
		m_UnderlineBuy = PanelWidget.Cast(m_Root.FindAnyWidget("UnderlineBuy"));
		m_UnderlineSell = PanelWidget.Cast(m_Root.FindAnyWidget("UnderlineSell"));
		m_List = WrapSpacerWidget.Cast(m_Root.FindAnyWidget("ItemList"));
	}

	protected void ApplyTheme()
	{
		if (!m_Window) return;

		m_Window.SetColor(COLOR_WINDOW);
		m_BtnClose.SetColor(COLOR_BUTTON_NEUTRAL);
		m_BtnConfirm.SetColor(COLOR_CONFIRM_DISABLED);
		m_Balance.SetColor(COLOR_ACCENT);
		m_Total.SetColor(COLOR_TEXT);
		m_Feedback.SetColor(COLOR_TEXT_MUTED);
		m_List.GetParent().SetColor(COLOR_LIST_BG);
	}

	protected void SelectTab(bool buy)
	{
		m_IsBuyTab = buy;
		if (!m_BtnTabBuy || !m_BtnTabSell) return;

		int activeColor = COLOR_TAB_ACTIVE;
		int inactiveColor = COLOR_TAB_INACTIVE;
		int accentVisible = COLOR_ACCENT;
		int accentHidden = COLOR_ACCENT_HIDDEN;
		if (!buy)
		{
			activeColor = COLOR_TAB_INACTIVE;
			inactiveColor = COLOR_TAB_ACTIVE;
			accentVisible = COLOR_ACCENT_HIDDEN;
			accentHidden = COLOR_ACCENT;
		}
		m_BtnTabBuy.SetColor(activeColor);
		m_BtnTabSell.SetColor(inactiveColor);
		m_UnderlineBuy.SetColor(accentVisible);
		m_UnderlineSell.SetColor(accentHidden);
		RebuildList();
	}

	protected void CopyFromCatalog(SDN_Catalog catalog)
	{
		m_BuyItems.Clear();
		m_SellItems.Clear();

		foreach (SDN_CatalogItem item : catalog.Items)
		{
			if (!item) continue;

			if (item.CanBuy == 1) m_BuyItems.Insert(BuildItemData(item, item.Price, item.Stock));
			if (item.CanSell == 1) m_SellItems.Insert(BuildItemData(item, item.SellPrice, m_MaxQuantity));
		}
	}

	protected SDN_TradeItemData BuildItemData(SDN_CatalogItem item, int price, int available)
	{
		SDN_TradeItemData data = new SDN_TradeItemData();
		data.ClassName = item.ClassName;
		data.DisplayName = item.DisplayName;
		data.UnitPrice = price;
		data.Available = available;
		data.Accepted = true;
		return data;
	}

	protected void RebuildList()
	{
		if (!m_List) return;
		ClearRows();

		array<ref SDN_TradeItemData> items = m_BuyItems;
		if (!m_IsBuyTab) items = m_SellItems;

		for (int i = 0; i < items.Count(); i++)
		{
			SDN_TradeRowView row = new SDN_TradeRowView(items[i], this, m_List);
			int rowColor = COLOR_ROW_B;
			if (i % 2 == 0) rowColor = COLOR_ROW_A;
			row.SetBaseColor(rowColor);
			m_Rows.Insert(row);
		}

		UpdateFooter();
	}

	protected void ClearRows()
	{
		foreach (SDN_TradeRowView row : m_Rows)
		{
			if (row) row.Destroy();
		}
		m_Rows.Clear();
	}

	protected void UpdateFooter()
	{
		if (!m_Total || !m_BtnConfirm) return;

		m_Total.SetText("TOTAL  " + FormatMoney(GetSelectedTotal()) + " RUB");
		int confirmColor = COLOR_CONFIRM_DISABLED;
		if (GetSelectedCount() > 0) confirmColor = COLOR_CONFIRM;
		m_BtnConfirm.SetColor(confirmColor);
	}

	protected int GetSelectedTotal()
	{
		int total = 0;
		foreach (SDN_TradeRowView row : m_Rows)
			total += row.GetTotal();
		return total;
	}

	protected int GetSelectedCount()
	{
		int count = 0;
		foreach (SDN_TradeRowView row : m_Rows)
		{
			if (row.GetQuantity() > 0) count++;
		}
		return count;
	}

	protected void ConfirmTrade()
	{
		int mode = SDN_TradeConstants.TRADE_MODE_BUY;
		if (!m_IsBuyTab) mode = SDN_TradeConstants.TRADE_MODE_SELL;

		if (m_IsBuyTab && GetSelectedTotal() > m_PlayerBalance)
		{
			ShowFeedback("Saldo insuficiente.", false);
			return;
		}

		int requests = 0;
		foreach (SDN_TradeRowView row : m_Rows)
		{
			int qty = row.GetQuantity();
			if (qty <= 0) continue;

			SDN_TraderClient.GetInstance().SendTrade(m_TraderId, row.GetClassName(), qty, mode);
			requests++;
		}

		if (requests == 0)
		{
			ShowFeedback("Selecione ao menos um item.", false);
			return;
		}

		ShowFeedback("Enviando negocio...", true);
	}

	protected void ShowFeedback(string message, bool success)
	{
		if (!m_Feedback) return;

		m_Feedback.SetText(message);
		int feedbackColor = COLOR_DANGER;
		if (success) feedbackColor = COLOR_SUCCESS;
		m_Feedback.SetColor(feedbackColor);

		m_FeedbackToken++;
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(ClearFeedback, 4000, false, m_FeedbackToken);
	}

	protected void ClearFeedback(int token)
	{
		if (token != m_FeedbackToken) return;
		if (m_Feedback) m_Feedback.SetText("");
	}

	protected void CloseMenu()
	{
		GetGame().GetUIManager().Back();
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != MouseState.LEFT) return false;

		if (w == m_BtnClose) { CloseMenu(); return true; }
		if (w == m_BtnTabBuy) { SelectTab(true); return true; }
		if (w == m_BtnTabSell) { SelectTab(false); return true; }
		if (w == m_BtnConfirm) { ConfirmTrade(); return true; }
		return false;
	}
}
