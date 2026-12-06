# Reci Common UI

[English](README.md) · 한국어

![데모의 Lists page: −와 + button이 있는 entry, outline으로 표시된 focus된 entry, 키보드 key hint](Docs/Images/demo.png)

Reci Common UI는 CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인입니다.

CommonUI의 기본 입력 경로는 포커스보다 앞서는 화면 단위 키 처리를 제공하지 않고, UI 방향 이동에 Enhanced Input 매핑을 반영하지 못합니다. Reci Common UI는 기본 경로 앞단에 **입력 조정 레이어**를 두어 이를 보완하고, 그 위에서 동작하는 컴포넌트를 제공합니다.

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

추가적으로, Reci Common UI 위에 최소한의 프로젝트 설정으로 얹어 쓸 수 있는 프로덕션 컴포넌트와 메뉴 설계 구조를 함께 제공하며, 게임 고유의 비주얼과 스타일은 Widget Blueprint에서 자유롭게 커스터마이징할 수 있습니다.

이 저장소에는 플러그인(`Plugins/ReciCommonUI`)과 데모 프로젝트가 함께 들어 있습니다.

## Main Features

### InputFocusCoordinator

- 프로세스 전역 온디맨드 입력 전처리기 하나로 입력을 조정합니다.
- 팝업 → 스크린 키 캡처 → 스크린 액션 → 포커스 컨트롤 순으로 단일 목적지를 결정합니다.
- 플레이어별 Enhanced Input 매핑을 Slate 내비게이션에 반영하고, 선점된 키를 힌트에서 제외합니다.

### Core Reci Widget

- 입력 장치가 바뀌어도 화면 안의 유효한 포커스를 오버라이드 없이 유지합니다.
- 엔트리 내부 컨트롤까지 포커스가 닿는 Persistent 리스트와 프레임 독립 스크롤을 제공합니다.
- 동적 키 힌트, 포커스 스타일 버튼, 최상위 팝업 레이어 드롭다운을 제공합니다.

### Presentation Reci Widget

- Core Reci Public API와 확장 포인트만으로 구현된 프레젠테이션 위젯 모듈입니다.
- Reci Carousel Scroll Box, Reci Advanced List, Reci Two Level List Base를 제공합니다.

## 모듈

widget은 runtime module 두 개에 있습니다.

- **ReciCommonUI**(core): Reci Activatable Widget, Reci List와 layout host Reci Vertical Box, Reci Horizontal Box,
  Reci Tile Box, Reci Scroll Box, Reci Focus Style Button Base, Reci Mapped Key Text, Reci Text Block, Reci Dropdown
  Base와 Reci Dropdown Popup, 그리고 Reci UI Input Data class.
- **ReciCommonUIWidgets**(선택): Reci Carousel Scroll Box(looping carousel), Reci Advanced List, Reci Two Level
  List Base. 이 widget들은 core의 public API만 씁니다.

## 요구 사항

- Unreal Engine 5.8.
- C++ 프로젝트. 플러그인은 source로 배포되어 에디터가 compile하므로 Visual Studio 2022와 workload **Game
  development with C++**가 필요합니다.
- CommonUI 플러그인(CommonInput module 포함)과 Enhanced Input 플러그인. Reci Common UI가 둘 다 켭니다.

## 설치

`Plugins/ReciCommonUI`를 프로젝트의 `Plugins` 폴더에 복사한 뒤 `.uproject`를 열고 에디터가 module을 rebuild하게
합니다.

## 최소 프로젝트 설정

- Project Settings > Engine > General Settings > Default Classes > **Game Viewport Client Class** =
  `CommonGameViewportClient`(또는 그 subclass).
- Project Settings > Game > Common Input Settings > Input: **Input Data** = click, Back, navigation 네 방향 action을
  갖춘 **Reci UI Input Data**, **Enable Enhanced Input Support**를 켭니다.
- Project Settings > Engine > User Interface > Focus > **Render Focus Rule** = `Never`.
- `Config/DefaultEngine.ini`:

  ```ini
  [ConsoleVariables]
  CommonUI.ShouldVirtualAcceptSimulateMouseButton=0
  ```

- widget을 쓰는 C++ module은 `ReciCommonUIWidgets`에 의존해야 합니다. Blueprint는 아무것도 필요 없습니다.

Project Settings > Plugins > Reci Common UI에는 선택 설정 Navigation(Tab Navigation, Stick Dominant Axis)과 Motion이
있습니다. 각 설정은 참고 문서 [DESIGN.md](Docs/DESIGN.md)에 설명되어 있습니다.

## 데모

`ReciCommonUIDemo.uproject`를 열고 module rebuild를 물으면 **Yes**를 누릅니다. 에디터와 게임은
`/ReciCommonUI/Demo/DemoMap`에서 시작합니다. Play를 누릅니다. 데모 자산은 `Plugins/ReciCommonUI/Content/Demo`에
있습니다(Content Browser > Settings > Show Plugin Content). level Blueprint가 `WBP_DemoComposer`를 띄우고, Composer가
`WBP_DemoScreen`을 push합니다. 화면에는 tab page 여섯 개가 있습니다.

- **Lists**: −/+ 버튼, Left와 Right, 옆 방향 drag로 value가 바뀌는 entry, 그리고 자기 key를 가진 버튼.
- **Choices**: text와 enum에서 만든 dropdown, 그리고 device마다 고정된 key-binding row.
- **Carousel**: selected card가 커지는 looping carousel.
- **Grid**: tile을 Accept나 click으로 toggle하는 Multi selection Tile Box.
- **Modal**: Composer에 요청해 `ModalStack`에 Is Modal dialog를 띄우는 버튼. dialog는 자기 Back handler입니다.
- **Two-Level**: child carousel을 가진 카테고리. On Confirmed가 그 쌍을 보여 줍니다.

## 문서

- **[GitHub 위키](https://github.com/shjh3117/ReciCommonUI/wiki)**: [Home](https://github.com/shjh3117/ReciCommonUI/wiki) · [Getting Started](https://github.com/shjh3117/ReciCommonUI/wiki/Getting-Started) · [Feature Specification](https://github.com/shjh3117/ReciCommonUI/wiki/Feature-Specification).
- **[가이드](Docs/Guide.ko.md)**: 빈 C++ 프로젝트에서 시작해 Unreal Editor에서 menu screen을 단계별로 만듭니다.
- **[SPEC.ko.md](Docs/SPEC.ko.md)**: 플러그인이 제공하는 클래스·속성·이벤트와 UI 조립 레시피(사람·AI 에이전트 공용).
- **[DESIGN.md](Docs/DESIGN.md)**: 설계 원칙·화면 구조·입력 라우팅·컨트롤 동작 규칙.
- **[Operations.md](Docs/Operations.md)**: 빌드, 102개 자동화 테스트, PIE 수동 QA, 트러블슈팅.
- **[CHANGELOG.md](CHANGELOG.md)**: 버전별 변경 이력.

## License

MIT. [Plugins/ReciCommonUI/LICENSE](Plugins/ReciCommonUI/LICENSE)를 참고하세요.
