# SDN_TraderDinamico

Menu de comércio (UI) para o projeto "Economia de Trading NPC Dinâmico" — DayZ 1.30, padrão de projeto **SDN_**.

## Estrutura

```text
gui/
  layouts/
    SDN_TradeMenu.layout        Menu de trade (janela, abas, lista, rodapé)
    SDN_TradeItemRow.layout     Linha de item (instanciada por script na lista)
scripts/
  4_World/
    SDN_TradeMenuUI.c           Controller client-side do menu
```

## Requisito de build

No `config.cpp` do addon de scripts, o prefixo deve ser `SDN_TraderDinamico` — os caminhos de layout em `SDN_TradeMenuUI.c` assumem esse prefixo:

```cpp
class CfgPatches
{
	class SDN_TraderDinamico
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 1.30;
	};
};

class CfgMods
{
	class SDN_TraderDinamico
	{
		prefix = "SDN_TraderDinamico";
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};
		class defs
		{
			class gameScriptModule { value = ""; files[] = {"SDN_TraderDinamico/scripts/4_World"}; };
		};
	};
};
```

## Integração

```c
// Abrir o menu (client, ao receber o RPC do servidor)
SDN_TradeMenuUI.GetInstance().Open(traderName, saldo, buyItems, sellItems);

// Intenção de trade (client -> server)
SDN_TradeMenuUI.GetInstance().GetOnTradeConfirmed().Insert(OnTradeConfirmed);

// Resposta do servidor
SDN_TradeMenuUI.GetInstance().OnTradeResult(success, motivo);
SDN_TradeMenuUI.GetInstance().UpdateBalance(novoSaldo);
```

Toda validação de trade é server-side; o menu envia apenas a intenção (`SDN_TradeRequest`).
