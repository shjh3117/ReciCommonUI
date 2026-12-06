# Reci Common UI

English · [한국어](README.ko.md)

![The demo's Lists page: entries with − and + buttons, the focused entry outlined, and key hints for the keyboard](Docs/Images/demo.png)

Reci Common UI is an Unreal Engine plugin built on CommonUI that unifies input and sets out a structure for building game menus.

CommonUI's default input path offers no screen-level key handling ahead of focus, and cannot reflect Enhanced Input mappings in UI directional navigation. Reci Common UI puts an **input coordination layer** in front of the default path to fill these gaps, and provides components that run on top of it.

```mermaid
%%{init: {'theme': 'neutral', 'flowchart': {'useMaxWidth': false}}}%%
flowchart TB
    Key["Key input"]
    Widgets["Reci widgets<br/>Dropdown · Screen<br/>List · Key hint"]
    Layer["<b>Input Coordination Layer</b><br/>InputFocusCoordinator<br/><br/>Screen-level keys<br/>before focus<br/>UI navigation<br/>via Enhanced Input"]
    Handled["Handled by Reci"]
    Stock["Default input path<br/>CommonUI · Slate"]

    Key -->|input| Layer
    Widgets -.->|register| Layer
    Layer -->|handled| Handled
    Layer -->|not handled| Stock
    style Layer stroke-width:2px
```

In addition, it provides production components and a menu design structure that you can put on top of Reci Common UI with minimal project setup, while the visuals and styles unique to your game stay freely customizable in Widget Blueprints.

This repository contains the plugin (`Plugins/ReciCommonUI`) and a demo project.

## Main Features

### InputFocusCoordinator

- Coordinates input with a single process-wide, on-demand input preprocessor.
- Decides a single destination in this order: popup, screen key capture, screen action, focused control.
- Reflects each player's Enhanced Input mappings in Slate navigation, and leaves keys that are already taken out of key hints.

### Core Reci Widget

- Keeps a valid focus inside the screen when the input device changes, with no override.
- Provides persistent lists whose focus reaches the controls inside an entry, and frame-rate-independent scrolling.
- Provides dynamic key hints, focus-style buttons, and dropdowns on the topmost popup layer.

### Presentation Reci Widget

- A presentation widget module implemented only with the Core Reci public API and extension points.
- Provides Reci Carousel Scroll Box, Reci Advanced List, and Reci Two Level List Base.

## Modules

Widgets, in two runtime modules:

- **ReciCommonUI** (core): Reci Activatable Widget, Reci List with the Reci Vertical Box, Reci Horizontal Box and
  Reci Tile Box layout hosts, Reci Scroll Box, Reci Focus Style Button Base, Reci Mapped Key Text, Reci Text Block,
  Reci Dropdown Base and Reci Dropdown Popup, and the Reci UI Input Data class.
- **ReciCommonUIWidgets** (optional): Reci Carousel Scroll Box (looping carousel), Reci Advanced List and Reci Two
  Level List Base. These widgets use only the core's public API.

## Requirements

- Unreal Engine 5.8.
- A C++ project. The plugin ships as source, so the editor compiles it; this needs Visual Studio 2022 with the
  workload **Game development with C++**.
- The CommonUI plugin (it contains the CommonInput module) and the Enhanced Input plugin. Reci Common UI enables both.

## Installation

Copy `Plugins/ReciCommonUI` into your project's `Plugins` folder, then open the `.uproject` and let the editor rebuild
the modules.

## Minimum project setup

- Project Settings > Engine > General Settings > Default Classes > **Game Viewport Client Class** = `CommonGameViewportClient`
  (or a subclass).
- Project Settings > Game > Common Input Settings > Input: **Input Data** = a **Reci UI Input Data** with the click, Back and four
  navigation actions, and **Enable Enhanced Input Support** on.
- Project Settings > Engine > User Interface > Focus > **Render Focus Rule** = `Never`.
- `Config/DefaultEngine.ini`:

  ```ini
  [ConsoleVariables]
  CommonUI.ShouldVirtualAcceptSimulateMouseButton=0
  ```

- A C++ module that uses the widgets depends on `ReciCommonUIWidgets`. Blueprints need nothing.

Project Settings > Plugins > Reci Common UI holds the optional Navigation (Tab Navigation, Stick Dominant Axis) and Motion
settings. [DESIGN.md](Docs/DESIGN.md) (reference) explains each setting.

## Demo

Open `ReciCommonUIDemo.uproject` and answer **Yes** when the editor asks to rebuild the modules. The editor and the
game start in `/ReciCommonUI/Demo/DemoMap`; press Play. The demo assets are in `Plugins/ReciCommonUI/Content/Demo`
(Content Browser > Settings > Show Plugin Content). The level Blueprint shows `WBP_DemoComposer`, which pushes
`WBP_DemoScreen`. The screen has six tab pages:

- **Lists**: entries whose value changes with −/+ buttons, Left and Right, or a sideways drag, and a button with its
  own key.
- **Choices**: dropdowns built from text and from an enum, and a key-binding row fixed per device.
- **Carousel**: a looping carousel whose selected card grows.
- **Grid**: a Multi selection Tile Box whose tiles toggle with Accept or a click.
- **Modal**: a button that asks the Composer to show an Is Modal dialog on its `ModalStack`; the dialog is its own Back
  handler.
- **Two-Level**: categories with a child carousel each; On Confirmed shows the pair.

## Docs

- **[GitHub Wiki](https://github.com/shjh3117/ReciCommonUI/wiki)**: [Home](https://github.com/shjh3117/ReciCommonUI/wiki) · [Getting Started](https://github.com/shjh3117/ReciCommonUI/wiki/Getting-Started) · [Feature Specification](https://github.com/shjh3117/ReciCommonUI/wiki/Feature-Specification) (Korean).
- **[Guide](Docs/Guide.md)**: build a menu screen step by step in the Unreal Editor from an empty C++ project.
- **[SPEC.md](Docs/SPEC.md)**: what the plugin provides under the editor's names, and how to assemble UI with it (for people and AI agents).
- **[DESIGN.md](Docs/DESIGN.md)** *(Korean)*: design principles, architecture, input routing, and control behavior rules.
- **[Operations.md](Docs/Operations.md)** *(Korean)*: build, 102 automated tests, PIE manual QA, and troubleshooting.
- **[CHANGELOG.md](CHANGELOG.md)**: version history.

## License

MIT. See [Plugins/ReciCommonUI/LICENSE](Plugins/ReciCommonUI/LICENSE).
