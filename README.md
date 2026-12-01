# SDN_TraderDinamico

Sistema de economia de trading com NPCs dinâmicos para DayZ 1.30, seguindo o padrão de projeto **SDN_**.

Traders NPC (mercador ambulante, colecionador, armamenteiro, médico, mecânico e contrabandista) são criados automaticamente no servidor a partir de `spawn_points.json`, com estoque persistente, preços dinâmicos por escassez (0.5x a 3x), menu de trade Comprar/Vender e comandos de administração via chat.

## Estrutura do repositório

```
addons/SDN_TraderDinamico_Scripts/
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
config/SDN_TraderDinamico/
  traders.json                                Tipos de trader, itens, preços base, estoques
  spawn_points.json                           Posições/orientação por Id de trader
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

O PBO precisa ser gerado com o **prefixo** `SDN_TraderDinamico_Scripts` (os caminhos dos layouts dependem disso).

### pboProject ( Mikero )
```
P:\SDN_TraderDinamico_Scripts\
  config.cpp
  gui\layouts\*.layout
  scripts\3_Game\*.c
  scripts\4_World\*.c
  scripts\5_Mission\*.c
```
Copie o conteúdo de `addons/SDN_TraderDinamico_Scripts/` para `P:\SDN_TraderDinamico_Scripts\`, depois:
```
pboProject -P -S -M=@SDN_TraderDinamico\Addons P:\SDN_TraderDinamico_Scripts
```
O resultado será `@SDN_TraderDinamico\Addons\SDN_TraderDinamico_Scripts.pbo`.

### AddonBuilder
- Addon source: pasta `SDN_TraderDinamico_Scripts` (conteúdo de `addons/`).
- Output: `@SDN_TraderDinamico\Addons`.
- Marque "Clear temp folder", mantenha "BinARIZE config.cpp" habilitado (gera config.bin).

Crie `@SDN_TraderDinamico/keys/` com o `.bikey` da sua assinatura (pboProject gera o `.bisign` com `-S`).

## Instalação do servidor

1. Copie `@SDN_TraderDinamico` para a raiz do servidor.
2. Inicie com:
```
-mod=@SDN_TraderDinamico
```
3. Primeira execução: o mod cria automaticamente os diretórios e os 6 configs padrão em
```
profiles/SDN_MODS/SDN_TraderDinamico/
```
e o log em
```
profiles/SDN_MODS/SDNLOGS/SDN_TraderDinamico/SDN_TraderDinamico.log
```
(com rotação diária para `SDN_TraderDinamico_YYYY-MM-DD.log`).
4. Edite `spawn_points.json` com as posições reais (formato `"x y z"`; altura `0` com `ECE_TRACE` encaixa no chão) e use no chat, como admin, `!sdn reload` + `!sdn respawn`.
5. Coloque seu SteamID64 em `admin.json > AdminSteamIds`.

## Instalação do cliente

Copie `@SDN_TraderDinamico` para o cliente e adicione `-mod=@SDN_TraderDinamico` (ou publique na Workshop). O menu e a ação de interação rodam no cliente; o servidor valida tudo.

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

## Persistência

Estoque é salvo em `profiles/SDN_MODS/SDN_TraderDinamico/SDN_state.json` após **cada** transação e reposição, e recarregado no boot do servidor (crash-proof).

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
- Configs em `profiles/SDN_MODS/SDN_TraderDinamico/`; logs em `profiles/SDN_MODS/SDNLOGS/SDN_TraderDinamico/` (nomes idênticos).
- Sem comentários no código, guard clauses, funções curtas, `override` + `super`, `CallLater` em vez de threads.
- Desvios do spec original: `spawn_points.json` em JSON (não CSV) por segurança de API; classnames de moeda 100% configuráveis em `currency.json` porque o vanilla não traz itens de dinheiro.
