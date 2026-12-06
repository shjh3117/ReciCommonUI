# Reci Common UI implementation spec

**English** · [한국어](SPEC.ko.md)  
> Design rules: [DESIGN.md](DESIGN.md) (Korean) · Tutorial: [Guide.md](Guide.md) · Testing & troubleshooting: [Operations.md](Operations.md) (Korean)

This file states what the plugin provides and how to assemble UI with it. It is written for people and AI agents that build screens. Names match the Unreal Editor (C++ name in parentheses where it differs).

## Setup

All four are required:

| Where | Setting |
| --- | --- |
| Engine > General Settings > Default Classes | **Game Viewport Client Class** = `CommonGameViewportClient` (or a subclass) |
| Engine > User Interface > Focus | **Render Focus Rule** = `Never` |
| Game > Common Input Settings > Input | **Enable Enhanced Input Support** ✓; **Input Data** = Blueprint subclass of `ReciUIInputData` |
| `Config/DefaultEngine.ini` | `[ConsoleVariables]` `CommonUI.ShouldVirtualAcceptSimulateMouseButton=0` |

- **Input Data subclass**: sets Navigation Up/Down/Left/Right, Click and Back actions (`Mapped Keys Replace Default Keys` ✓).
- **Restart the editor** after changing Viewport Client, Enhanced Input support or Input Data.
- **C++ / Optional**: C++ modules using optional widgets depend on `ReciCommonUIWidgets` (Blueprints need nothing). Optional settings live under Project Settings > Plugins > Reci Common UI (`Tab Navigation`, `Stick Dominant Axis`, `Default Motion Scale`).

## Structure

Build UI in four layers. References point down only; lower layers request upward via `On…` dispatchers.

| Layer | Parent class | Owns |
| --- | --- | --- |
| **Composer** | `CommonActivatableWidget` (Auto Activate ✓) | One per map. Adds UI Input Mapping Context, owns `Stack` and `ModalStack`, pushes first Screen in Construct, binds `On…` dispatchers, pushes modals, changes maps. |
| **Screen** | `ReciActivatableWidget` (Auto Activate off) | One screen: layout, input, initial focus, Back. Requests everything else via `On…` dispatchers. |
| **Shared widgets & data** | `ReciFocusStyleButtonBase` / `UserWidget` / `Object` | Entries, buttons, hints, item data. **Never** derive from `CommonActivatableWidget`. |
| **Reci Common UI** | C++ | Lists, scrolling, focus, screen input, key hints. |

- **Level Blueprint (`BeginPlay`)**: Create Widget (Composer, player controller 0) → Add to Viewport → Set Input Mode UI Only → Set Show Mouse Cursor ✓.
- **Composer (`Construct`)**: Get Owning Player → Get EnhancedInputLocalPlayerSubsystem → Add Mapping Context → Stack Push Widget (Screen).

## Classes

### Core module (`ReciCommonUI`)

| Class / Interface | Use | Key Properties · Functions · Events |
| --- | --- | --- |
| **Reci Activatable Widget** (`UReciActivatableWidget`) | Screen & dialog base (keeps valid focus across input-method changes with no override) | `Desired Focus Widget`, `Is Back Handler`, `Is Modal` |
| **Reci List** (`UReciList`) | Persistent list (one live widget per item) | **Props**: `Entry Widget Class`, `Selection Mode`, `Focus On Navigation`, `Selection Follows Navigation`, `Confirm On Item Click`, `Allow Pointer Hover`, `Focus On Pointer Hover`, `Show Driven Item Cursor`, `Looping Entries`<br>**Fns**: `Set List Items`, `Set Text List Items`, `Set Looping Entries`, `Add/Insert/Remove/Clear`, `Set/Get Driven Item Index`, `Get Hosted Focus Target`, `Get Hosted Entry Button`, `Set/Get Focused/Selected Item (Index)`, `Confirm Focused Item`<br>**Events**: `On Item Selected/Selection Changed/Focused/Driven/Clicked/Confirmed`, `On Navigation Input(Direction)` |
| **Reci Vertical / Horizontal / Tile Box** | List layout host & key handler | `Item Spacing`, `Wrap Navigation` · Horizontal: `Fill Entries` · Tile: `Entry Size`, `Fixed Columns`, `Flow Orientation` |
| **Reci Scroll Box** | Frame-rate independent viewport | `Drag Trigger Distance`, `Wheel Scroll Amount`, `Navigate With Mouse Wheel`, `Scroll Motion`, `Inertia Deceleration` |
| **Reci Focus Style Button Base** | Button & entry base (draws focus with CommonUI Style) | `Style`, `Focus On Hover`, `Hint Input Action`, `Show Triggering Action In Action Bar`, `Max Display Scale`, `Triggering Enhanced Input Action` · **Fns**: `Set Key Cursor Visual`, `Set Display Scale` |
| **Reci Mapped Key Text** | Current-device keys of input actions | `Enhanced Input Action`, `Additional Input Actions`, `Key Device`, `Style`, `Hide When Unmapped` (✓), `Key Capture Hint`, `Key Name Overrides` · **Fns**: `Set Enhanced Input Actions`, `Shows Keys` · **Ev**: `On Shows Keys Changed` |
| **Reci Dropdown Base / Popup** | Dropdown button and popup | `Dropdown Popup Class`, `Dropdown Entry Widget Class` · **Fns**: `Set Dropdown Options/Enum`, `Set Selected Index`, `Open/Close/Toggle Dropdown` · **Ev**: `On Selection Changed`, `On Dropdown Open Changed` |
| **Reci Text Block** | Common Text with line limit | `Max Lines` |
| **Reci UI Input Data** | Enhanced Input Navigation/Click/Back | `Navigation Up/Down/Left/Right Action`, `Mapped Keys Replace Default Keys` |
| **Reci List Item** / **Text List Item** / **Entry Emphasis** *(Interfaces)* | Entry binding & emphasis | `Event Set List Item Object`, `Event Set List Item Text` (`Reci Text List Item Button Base` provided), `Event On Item Emphasis Changed(0–1)` |
| **Reci Screen Input** *(Interface)* & Library | Screen keys stock routing cannot deliver | `Handle Reci Screen Action`, `Is Reci Screen Action Suspended`, `Handle Reci Screen Key`, `Is Capturing Reci Screen Keys` · **Lib**: `Register/Unregister Screen Input`, `Check Screen Reachability`, `Is Key Mapped To Action` |
| **Reci Motion Subsystem** | Per-player motion scale | `Set Motion Scale`, `Get Motion Scale` |

### Optional module (`ReciCommonUIWidgets`)

| Class / Interface | Use | Key Members |
| --- | --- | --- |
| **Reci Carousel Scroll Box** | Looping carousel centring the selected item | `Snap To Closest Item`, `Snap Delay`, `Center Motion`, `Presentation Blend Distance` · `Set/Get Centered Item Index` · `On Centered Item Changed` |
| **Reci Advanced List** | `Reci List` with a second main presentation per item | `Main Entry Widget Class`, `Initial Main Item Index`, `Main Presentation Follows Focus`, `Confirm Main Item On Click` |
| **Reci Two Level List Base / Item Base / Entry** | Parent rows with orthogonal child lists | `ParentList`/`ChildList` (`BindWidget`), `Synchronize Child Selection` · `Set Items(Items, Child Count provider)`, `Select Child`, `Confirm Selection` · `On Focused Parent Changed`, `On Selection Changed`, `On Confirmed` · Entry: `Set Child Item`, `Update Two Level State` |

## Recipes

### List in a Screen
1. **Hierarchy**: `Reci Vertical/Horizontal/Tile Box` > `Reci List` (`Is Variable` ✓). For scrolling, wrap the box as the sole child of `Reci Scroll Box`.
2. **List**: set `Entry Widget Class` and `Selection Mode` by role ([DESIGN.md, Lists](DESIGN.md#lists): `None`, `Single`, or `Multi`).
3. **Items**: create item objects in `Construct` and call `Set List Items`. Edit objects and call `Set List Items` again to refresh while keeping focus and scroll position.
4. **Value changes from keys**: handle cross-axis input in `On Navigation Input` via `Get Hosted Entry Button(Get Driven Item Index)`.

### Entry widget
- Parent `Reci Focus Style Button Base` + interface `Reci List Item` (`Event Set List Item Object`).
- Set `Is Focusable` off on nested buttons (−, +). Set `Style` in Class Defaults.

### Button with its own key & Key hint line
- **Own key**: set `Triggering Enhanced Input Action` and add a `Reci Mapped Key Text` named exactly `InputActionWidget`. Use `Hint Input Action` only for keys handled by the screen (e.g. Back).
- **Hint line**: put list-driving keys in a `Reci Mapped Key Text` and set Visibility to `Hidden` when `Shows Keys` is false (`On Shows Keys Changed`).

### Initial focus · Back · Modal dialog
- **Initial focus**: derive Screens/dialogs from `Reci Activatable Widget` and set **`Desired Focus Widget`** (no override needed). If opening focus differs, call `Set Driven Item Index(0, Give Focus ✓)` after `Set List Items` in `Construct`.
- **Back**: `Is Back Handler` ✓ + override `On Handle Back Action` returning `true`. Map Back to `Escape` and `Backspace` (test with `Backspace` in PIE).
- **Modal dialog**: `Is Modal` ✓, `Is Back Handler` ✓, `Desired Focus Widget` set. Screen raises `On…Requested` → Composer pushes onto `ModalStack` → returns `On Closed` result via a Screen function.

### Screen keys (only when stock routing cannot do it)
1. Implement `Reci Screen Input` on the Screen.
2. Call `Register Screen Input(self)` on activation and `Unregister Screen Input` on deactivation.
3. Handle Screen Input Mapping actions in `Handle Reci Screen Action` (return `true`; triggers/modifiers do not apply).
4. For key-binding capture, use `Handle Reci Screen Key` while `Is Capturing Reci Screen Keys` is `true`.
5. Run `Check Screen Reachability` to find unreachable controls or actions.

## Do not

- Do not use CommonUI `List View` / `Tile View` for lists with focusable controls inside entries (use `Reci List`; use `List View` for long simple lists).
- Do not derive entries or shared widgets from `CommonActivatableWidget`.
- Do not hardcode key names, disable `Hide When Unmapped`, or replace `Triggering Enhanced Input Action` with `Hint Input Action` + a screen branch.

## Verify

See [Operations.md](Operations.md) for editor build & automated test commands (`Automation RunTests ReciCommonUI`), `LogReciCommonUI` diagnostics, and the 4-device PIE manual QA checklist.
