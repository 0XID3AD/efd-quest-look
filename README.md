# EFD Quest Look

A new quest screen for EFD_Tasks in the style of the Escape From DayZ website. Interface only, no server code.

## Adding it

1. Put the folder `EFD_QuestLook` with your other addons and pack it like them. The prefix is the folder name.
2. Sign the PBO with your key and add it to the pack.
3. Restart the server.

Nothing in EFD_Tasks, its server half, the settings or the player data has to change. It loads after EFD_Tasks on its own, wherever the PBO sits. Take the PBO out and the old screen is back.

## How it fits into EFD_Tasks

| EFD_Tasks class | What happens to it |
|---|---|
| `EFTK_Menu` | modded: opens the new frame, or yours if a layout fails to load |
| `EFTK_SimpleMenu`, `EFTK_ChooserMenu` | modded: only `OnHide`, so switching views survives the closing menu |
| `EFTK_WholeLayout` | modded: hands out `efq_panel.layout` while the new screen is built |
| `EFTK_TaskPanel` | extended by `EFQ_Panel` |
| `EFTK_ClientStore` | modded: a look at the quests of a list that is not complete yet, nothing in it is changed |
| `EFTK_ConfirmModal`, `EFTK_CompleteOverlay` | extended for the question and the reward window |

## Tested

Made for EFD_Tasks 0.3.0-dev.10.1-split. Tested offline in DayZ 1.30 at 1920x1080 with a stand-in for the server half: every tab and trader, inside and outside a safe zone, with O and through a trader's Tasks, handing in, collecting, a full bag and the claim after it, refused requests, a list that comes in slowly, minimising the game and coming back, the switch to the classic view and the fallback.

## Use

EFD may use, change, merge and ship this.
