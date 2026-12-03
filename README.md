# SDN_DynamicTrader

Sistema de economia de trading com NPCs dinâmicos para DayZ 1.30, seguindo o padrão de projeto **SDN_**.

Traders NPC (mercador ambulante, colecionador, armamenteiro, médico, mecânico e contrabandista) são criados automaticamente no servidor a partir de `spawn_points.json`, com estoque persistente, preços dinâmicos por escassez (0.5x a 3x), menu de trade Comprar/Vender e comandos de administração via chat.

## Estrutura do repositório

```
addons/SDN_DynamicTrader/
  config.cpp                                  CfgMods + CfgPatches + CfgVehicles (SDN_TraderNPC)
  gui/layouts/
    SDN_TradeMenu.layout                      Menu principal (660x700)
    SDN_TradeItemRow.layout                   Linha de item (44px)
  scripts/
    3_Game/
      SDN_TradeData.c                         Classes de dados, configs JSON e payloads de RPC
    4_World/
      SDN_TradeMenuUI.c                       Menu (UIScriptedMenu) Comprar/Vender
      SDN_TraderClient.c                      Singleton cliente: RPCs de resposta, envio de trades
      SDN_TraderServer.c                      Singleton servidor: configs, spawn, RPCs, validação,
                                              persistência, reposição, logs, comandos admin
      SDN_MoneyHelper.c                       Dinheiro: contagem, cobrança com troco, pagamento
      SDN_TraderNPC.c                         NPC (herda SurvivorBase), id sincronizado, imortal
      SDN_ActionOpenTrade.c                   Ação de interação (ActionInteractBase)
      SDN_ActionConstructor.c                 Registro da ação (RegisterActions)
    5_Mission/
      SDN_MissionHooks.c                      modded MissionServer/MissionGameplay + comandos chat
config/SDN_DynamicTrader/
  traders.json                                Tipos de trader, itens, preços base, estoques
  spawn_points.json                           Posições, orientação e equipamento (Gear) por Id de trader
  economy.json                                Fatores de escassez e reposição
  currency.json                               Denominações de moeda (classname + valor)
  rules.json                                  Limites de trade, distância, cooldown
  admin.json                                  SteamIDs e prefixo de comandos
```

## Requisitos

- DayZ **1.30** (servidor e clientes carregam o mesmo mod).
- **Moeda física**: o mod usa itens de dinheiro no inventário. As classnames padrão (`MoneyRuble1/5/10/25/50/100/500`) pertencem ao mod de Trader (Dr Jones)/mods de dinheiro. O vanilla DayZ **não** possui itens de moeda. Se você não usa esse money mod, edite `currency.json` com as classnames do seu mod de dinheiro (ex.: `TraderPlus_Money_Ruble1`, `ExpansionBanknoteHryvnia`, `MoneyRuble` etc.) ou instale um money mod. A última denominação deve ter valor **1** para o troco fechar exato.
- Itens da `traders.json` padrão são do vanilla; qualquer classname de mod pode ser adicionada.

## Build do PBO

O PBO precisa ser gerado com o **prefixo** `SDN_DynamicTrader` (os caminhos dos layouts dependem disso).

### pboProject ( Mikero )
```
P:\SDN_DynamicTrader\
  config.cpp
  gui\layouts\*.layout
  scripts\3_Game\*.c
  scripts\4_World\*.c
  scripts\5_Mission\*.c
```
Copie o conteúdo de `addons/SDN_DynamicTrader/` para `P:\SDN_DynamicTrader\`, depois:
```
pboProject -P -S -M=@SDN_DynamicTrader\Addons P:\SDN_DynamicTrader
```
O resultado será `@SDN_DynamicTrader\Addons\SDN_DynamicTrader.pbo`.

### AddonBuilder
- Addon source: pasta `SDN_DynamicTrader` (conteúdo de `addons/`).
- Output: `@SDN_DynamicTrader\Addons`.
- Marque "Clear temp folder", mantenha "BinARIZE config.cpp" habilitado (gera config.bin).

Crie `@SDN_DynamicTrader/keys/` com o `.bikey` da sua assinatura (pboProject gera o `.bisign` com `-S`).

## Instalação do servidor

1. Copie `@SDN_DynamicTrader` para a raiz do servidor.
2. Inicie com:
```
-mod=@SDN_DynamicTrader
```
3. Primeira execução: o mod cria automaticamente os diretórios e os 6 configs padrão em
```
profiles/SDN_MODS/SDN_DynamicTrader/
```
e o log em
```
profiles/SDN_MODS/SDNLOGS/SDN_DynamicTrader/SDN_DynamicTrader.log
```
(com rotação diária para `SDN_DynamicTrader_YYYY-MM-DD.log`).
4. Coloque seu SteamID64 em `admin.json > AdminSteamIds`.
5. Ajuste `spawn_points.json` se quiser outras posições (formato `"x y z"`; altura `0` com `ECE_TRACE` encaixa no chão) e use no chat, como admin, `!sdn reload` + `!sdn respawn`.

## Instalação do cliente

Copie `@SDN_DynamicTrader` para o cliente e adicione `-mod=@SDN_DynamicTrader` (ou publique na Workshop). O menu e a ação de interação rodam no cliente; o servidor valida tudo.

## Uso

- Aproxime-se de um NPC trader (distância configurável, padrão 3 m) e use a ação **Negociar**.
- Abas **Comprar/Vender**, quantidade por linha, total e saldo no rodapé.
- Ao confirmar, cada linha vira um request RPC validado no servidor (distância, estoque, saldo, espaço, cooldown, flags Comprar/Vender).

## Preço dinâmico

```
razao      = estoqueAtual / max(estoqueInicial, 1)
fator      = 1 + (1 - razao) * ScarcitySensitivity   [limitado a Min..Max]
precoComp  = round(PrecoBase * fator)
precoVen   = round(PrecoBase * SellPricePercent / 100 * fator)
```

- Estoque cheio → preço mínimo (0.5x padrão); estoque zerado → preço máximo (3x padrão).
- Compra reduz estoque; venda devolve estoque (teto: `InitialStock * MaxStockMultiplier`).
- `economy.json > RestockEnabled/RestockIntervalMinutes` repõe o estoque inicial por timer (`CallLater`).

## Posições e equipamento dos traders (padrão, Chernarus)

Coordenadas de referência validadas (missoes oficiais DayZ); altura `0` + `ECE_TRACE` encaixa o NPC no chão.

| Id | Trader | Cidade | Position |
| --- | --- | --- | --- |
| 1 | Mercador Ambulante | Chernogorsk | `6063.0 0.0 1932.0` |
| 2 | Colecionador | Chernogorsk | `5934.0 0.0 2171.0` |
| 3 | Armamenteiro | Chernogorsk | `6200.0 0.0 2242.0` |
| 4 | Medico | Elektrozavodsk | `8748.0 0.0 2357.0` |
| 5 | Mecanico | Kamyshovo | `11831.0 0.0 3400.0` |
| 6 | Contrabandista | Berezino | `10709.0 0.0 9062.0` |

Cada ponto de spawn tem um array `Gear` com classnames de roupas/equipamento anexados ao NPC no spawn (`GetInventory().CreateAttachment`):

- Mercador: `TShirt_Grey`, `Jeans_Brown`, `AthleticShoes_Black`, `BeanieHat_Black`, `DryBag_Blue`
- Colecionador: `TShirt_White`, `Jeans_Black`, `Wellies_Black`, `CowboyHat_Brown`, `HuntingBag`
- Armamenteiro: `TShirt_Black`, `Jeans_Black`, `CombatBoots_Brown`, `BallisticHelmet_Black`, `BallisticVest`
- Medico: `TShirt_White`, `Jeans_Blue`, `AthleticShoes_Black`, `SurgicalMask`, `MountainBag_Red`
- Mecanico: `TShirt_Green`, `Jeans_Brown`, `Wellies_Brown`, `ConstructionHelmet_Orange`, `DryBag_Orange`
- Contrabandista: `TShirt_Black`, `Jeans_Grey`, `CombatBoots_Brown`, `BalaclavaMask_Black`, `DarkMotoHelmet_Black`, `HuntingBag`

Se um classname não existir no seu pacote, o NPC nasce sem a peça e o log registra `AVISO: falha ao vestir <item>` — nunca trava o servidor.

## Persistência

Estoque é salvo em `profiles/SDN_MODS/SDN_DynamicTrader/SDN_state.json` após **cada** transação e reposição, e recarregado no boot do servidor (crash-proof).

## Comandos admin (chat global, canal 0)

| Comando | Ação |
| --- | --- |
| `!sdn reload` | Recarrega os 6 JSONs e recria os NPCs |
| `!sdn respawn` | Recria os NPCs |
| `!sdn restock` | Repõe o estoque imediatamente |
| `!sdn state` | Resumo de traders/itens |
| `!sdn` | Ajuda |

Prefixo e permissões em `admin.json`.

## Referências de API (verificadas no 1.30 / TraderPlus V1)

- `modded class ActionConstructor { override void RegisterActions(TTypenameArray actions) { super...; actions.Insert(X); } }`
- `GetRPCManager().AddRPC(id, "Fn", instance, SingeplayerExecutionType.Client/Server)`; handler `void Fn(CallType, ParamsReadContext, PlayerIdentity, Object)`; `SendRPC(id, "Fn", Param, true, identity)`
- `modded class MissionServer { override void OnEvent(EventType, Param) { ... ChatMessageEventTypeID ... } }`
- `GetInventory().EnumerateInventory(InventoryTraversalType.*, items)`, `CreateInInventory`, `SetQuantity`, `GetQuantityMax`
- `CreateObjectEx("SDN_TraderNPC", pos, ECE_TRACE | ECE_UPDATEPATHGRAPH | ECE_CREATEPHYSICS)`
- `NotificationSystem.SendNotificationToPlayerIdentityExtended(identity, tempo, titulo, texto, "")`

## Notas de projeto (SDN_)

- Prefixo `SDN_` em classes, arquivos, pastas de config e de log.
- Configs em `profiles/SDN_MODS/SDN_DynamicTrader/`; logs em `profiles/SDN_MODS/SDNLOGS/SDN_DynamicTrader/` (nomes idênticos).
- Sem comentários no código, guard clauses, funções curtas, `override` + `super`, `CallLater` em vez de threads.
- Desvios do spec original: `spawn_points.json` em JSON (não CSV) por segurança de API; classnames de moeda 100% configuráveis em `currency.json` porque o vanilla não traz itens de dinheiro.
