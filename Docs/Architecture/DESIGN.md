# Reci Common UI 설계 (Architecture Hub)

> **문서 체계**: [Docs 허브](../README.md) · **설계 허브 (`DESIGN.md`)** · [입력 라우팅](InputRouting.md) · [컨트롤 동작](Controls.md) · [확장 · 보고](Extending.md) · [구현 스펙 (`SPEC.ko.md`)](../Reference/SPEC.ko.md)

이 문서는 Reci Common UI의 **목적, 15개 설계 원칙, 소유권, 4계층 화면 구조, 프로젝트 설정, 비목표, Known deviations**를 정의하는 최상위 기준 문서입니다. 모든 변경은 이 설계 문서 체계로 판단합니다.

동작 규칙은 [W3C APG keyboard practices](https://www.w3.org/WAI/ARIA/apg/practices/keyboard-interface/)를 Unreal에 맞게 옮기고 [CommonUI input technical guide](https://dev.epicgames.com/documentation/en-us/unreal-engine/commonui-input-technical-guide-for-unreal-engine?application_version=5.7)를 따릅니다. 웹 ARIA나 WCAG 준수를 주장하지 않으며, native Slate focus와 accessibility는 여전히 의미를 가집니다.

## 하위 설계 문서 지도

| 문서 | 다루는 범위 | 언제 읽는가 |
| --- | --- | --- |
| **[DESIGN.md](DESIGN.md)** *(현재 문서)* | 목적, 모듈 경계, 15개 원칙, 소유권, 화면 4계층, 프로젝트 설정, 비목표, Known deviations, 데모 | 전체 큰 그림, 아키텍처 판단 기준 확인 시 |
| **[InputRouting.md](InputRouting.md)** | 입력 라우팅 우선순위, Sticks(Dominant Axis), 포인터/터치, Screen Input, Raw Capture, Focus 배치 | 입력·포커스·장치 전환·모달 동작 수정 시 |
| **[Controls.md](Controls.md)** | 상태 모델, Lists(Role/Rebuild/Looping), 팝업/드롭다운, Key Hints, Two-Level List, Motion | 위젯별 동작 규칙·상태 계약 확인/수정 시 |
| **[Extending.md](Extending.md)** | 새 위젯·새 입력 배치 결정 트리, Extension Point, 보고(`ReciReport`), UE 업그레이드 접점 | 새 기능 추가, 진단 추가, 엔진 업그레이드 시 |

---

## 목적

CommonUI는 activatable screen, button input routing, style, input-method awareness를 제공합니다. 그러나 CommonUI의 `ListView` 기반 리스트는 entry widget을 재활용하고 focus를 row 단위로만 옮기므로 **entry 안의 widget에 focus가 닿을 수 없고**, hover·focus·selection·confirmation도 느슨하게만 묶여 있습니다.

Reci Common UI는 CommonUI, Enhanced Input, UMG, Slate 위에 **세 가지 gap**만 메웁니다.

1. **persistent entries의 list**: 모든 item이 살아 있는 widget을 가지므로 entry 안의 control이 focus를 받을 수 있고, list는 driven item, focus return, key cursor, centring을 selection과 분리해 다룹니다.
2. **하나의 interaction model**: hover, focus, selection, confirmation이 서로 분리되어 있고 키보드, 게임패드, 마우스, 터치에서 똑같이 동작합니다.
3. **선택적 input layer**: stock routing이 할 수 없는 일을 맡습니다(persistent entries 사이의 navigation, focus된 widget보다 먼저 받는 screen key, 타이밍 플러그인이 주는 key-down time, Enhanced Input을 따르는 Slate navigation). input preprocessor는 Reci control, screen, popup이 등록되어 있거나 Reci가 가져간 key·stick deflection이 유지되는 동안 설치되며, 마지막 것이 사라진 다음 프레임에 제거됩니다.

### 모듈 경계

이 플러그인은 gap을 메울 뿐 엔진 시스템을 대체하지 않으며, 두 개의 runtime module로 배포됩니다.

| 모듈 | 성격 | 포함 내용 | 의존 방향 |
| --- | --- | --- | --- |
| **ReciCommonUI** | Core (필수) | interaction model, input layer, list/layout/scroll/button/hint/dropdown, 위젯용 extension point | 엔진 · CommonUI · Enhanced Input만 의존 (`ReciCommonUIWidgets` 미참조) |
| **ReciCommonUIWidgets** | 선택 모듈 | stock widget이 구조상 만들 수 없는 presentation form (carousel, advanced list, two-level list 등) | `ReciCommonUI`의 public API만 사용. 미배치 시 비용 0 |

---

## 원칙

### 15개 원칙 한눈에 보기

| # | 원칙 | 한 줄 요약 |
| --- | --- | --- |
| **1** | Stock 우선, gap만 개입 | 엔진/CommonUI가 하는 일은 맡기고 사본을 두지 않음 |
| **2** | 단일 목적지, 선언된 순서 | 입력은 한 handler로만 가고, 처리한 것만 consume |
| **3** | 상태 분리 | hover·focus·driven item·selection·pressed·confirm은 독립 수명 |
| **4** | 한정된 효과, 안전한 기본값 | 미사용 시 비용 0, 전역 변경은 opt-in, 오류는 조용히 넘기지 않고 보고 |
| **5** | 보이는 포커스, 자체 style | key 사용 중 focus·key cursor는 항상 보이며 CommonUI style slot 재사용 |
| **6** | 진실한 키 힌트 | 하드코딩 금지; action binding 기반, 앞선 handler가 선점한 key는 제외 |
| **7** | C++ 동작, BP 외형 | 동작은 C++, 계층·외형은 Blueprint; 작성된 hierarchy 변조 금지 |
| **8** | 작은 조각, 단일 owner | list·layout·viewport·carousel·motion·screen·popup 각자 전담 owner |
| **9** | 데이터 무지 | list는 어떤 `UObject`든 수용, object identity가 키 |
| **10** | 게임 중립·자기 완결 | 게임 종속 언급 금지, 데모·테스트로 모든 공개 기능 입증 |
| **11** | 의존성보다 seam | 외부 시스템(key time 등)은 seam으로 연결, 미연결 시에도 정상 동작 |
| **12** | 모든 디바이스, 하나의 모델 | 4종 디바이스 동일 명령·상태; 장치 전환 시 선택 불변, 비가시 target 오작동 금지 |
| **13** | 방향 이동 & 도달 가능성 | 모든 control에 directional navigation 도달 가능(예외 시 대체 key+힌트 검증) |
| **14** | 안정된 presentation | entry 영구 유지(비-가상화, 긴 list는 `ListView`), 프레임 독립 motion + scale |
| **15** | 작고 입증된 public surface | 모든 공개 API는 사용처·문서·테스트 보유, 작업당 방법 하나, legacy/shim 없음 |

### 상세 규칙

1. **stock system을 쓰고, 명시된 gap에서만 개입한다.**
   - CommonUI, Enhanced Input, UMG, Slate가 하는 일이면 그것을 쓰며, 명시된 한계가 강제하는 곳에서만 stock path를 넘겨받습니다.
   - 판단에 쓰는 값(active layer, `Is Modal`, input mode, focus, action의 key)은 stock system에서 직접 읽으며 사본을 두지 않습니다.
   - Reci가 가로채는 path 위의 stock widget(text entry, key selector)은 계속 동작하거나, 그렇지 않으면 gap 목록에 올립니다.
   - stock widget이 만들 수 없는 presentation은 gap이지만, stock widget으로 낼 수 있는 외형은 gap이 아닙니다.
2. **입력마다 목적지는 하나, 순서는 선언된 대로; 처리한 것만 consume한다.**
   - 각 입력은 그 user의 handler 하나로만 가며, 선언된 우선순위([InputRouting.md](InputRouting.md#입력-라우팅-우선순위))를 따릅니다.
   - **Reci layer**란 등록된 screen, 열린 popup, 또는 Reci control의 activated screen이 focus를 쥐고 있는 곳입니다.
   - handler가 받았거나, press가 device를 바꾸며 focus를 옮겼거나, non-dominant stick direction일 때만 press를 consume하며, 그 밖에는 Slate navigation state를 건드리지 않습니다.
   - 한 번의 press는 최대 한 번만 confirm하며, repeat와 release는 screen이 바뀌더라도 press가 간 곳으로만 갑니다.
3. **수명이 다른 state는 따로 둔다.**
   - hover, focus, driven item, selection, pressed, confirm은 서로 다르며 선언된 coupling 없이는 어느 것도 다른 것을 바꾸지 않습니다.
   - hover는 selection·value를 절대 바꾸지 않으며 opt-in한 곳에서만 focus를 옮깁니다. navigation은 opt-in(`Single`의 `Selection Follows Navigation`)으로만 저장된 choice를 바꾸며, layout과 device 변경은 절대 바꾸지 않습니다.
4. **범위가 한정된 효과, 안전한 기본값, 조용히 넘어가는 것은 없다.**
   - Reci control이나 등록된 screen이 없는 screen에서는 아무것도 바꾸지 않으며, 미등록 시 입력당 비용이 없습니다.
   - 전역/플레이어 단위 변경(navigation config, Tab, 억제된 default key)은 프로젝트 opt-in(`Reci UI Input Data`·프로젝트 설정)을 기다립니다.
   - control 기본값은 하나의 [role](Controls.md#lists)이며, 작성자가 설정한 것(Enhanced Input trigger, CommonUI hold data, `Is Modal`, widget property)을 조용히 버리거나 무시하지 않고 [보고](Extending.md#보고)합니다.
5. **key가 작용하는 곳은 모두 보이며, control 자신의 style로 그린다.**
   - key 사용 중 focus와 key cursor는 같은 외형으로 보입니다. hover는 focus outline을 그리지 않고 selection은 key 작용 지점처럼 보이지 않습니다.
   - focus는 CommonUI style slot(`Hovered` + focus outline)을 재사용하며 별도의 `Focused` style은 없습니다.
6. **key는 input action에서 오고, hint는 사실을 말한다.**
   - 표시되는 모든 key는 현재 또는 명시된 device에 대한 player의 현재 binding이며, widget에 key 이름을 하드코딩하지 않습니다.
   - Reci button의 hint는 하나이며 앞선 handler가 가져가는 key는 절대 보이지 않습니다([Controls.md, Key hints](Controls.md#key-hints)).
7. **플러그인의 동작은 C++이고, hierarchy와 외형은 Widget Blueprint의 것이다.**
   - 동작은 Blueprint가 property·event로 구성하는 C++ base class에 있으며, 게임 자체의 screen 동작은 Blueprint여도 됩니다.
   - base는 compiler가 검사하는 bound name과 placement로 자식을 찾으며, 작성된 hierarchy를 편집·교체하지 않습니다. runtime wrapper를 끼워 넣으려면 문서에 밝힌 property가 필요하며 asset 재작성은 없습니다.
8. **작은 조각, 관심사마다 owner 하나.**
   - 데이터·selection·focus return(list source), topology·layout(layout host), scrolling(viewport), centring(carousel), animated value(motion), screen key(screen), popup 수명(owner), layer 간 focus restoration(CommonUI).
   - shared input preprocessor는 입력 owner 선택과 그에 필요한 state만 유지합니다.
9. **플러그인은 데이터를 모른다.**
   - list는 어떤 `UObject`든 담으며 object identity가 키입니다. 의미와 semantic ID는 게임의 것입니다.
10. **게임 중립적이며, 게임 없이도 완결된다.**
    - 플러그인 코드·주석·문서·데모는 어떤 게임도 언급하지 않습니다. 여러 게임이 공통으로 쓰는 UI 문제만 포함하며, 모든 공개 기능은 데모나 게임 없는 테스트로 입증합니다.
11. **의존성보다 seam.**
    - 엔진 module, CommonUI, Enhanced Input에만 의존합니다. 외부 기능(device key time 등)은 seam으로 연결하며, 호출 조건과 미호출 consume 목록을 명시하고 미연결 시에도 정상 동작합니다.
12. **모든 device, 하나의 model.**
    - 4종 device가 같은 command·state에 닿습니다. 허용 차이: 마우스만 hover, 터치는 key-binding row 외 hint 숨김, pointer click은 release 완료, stick은 threshold step.
    - device 변경은 presentation만 바꿀 뿐 저장된 choice는 불변이며 active screen 안의 유효한 focus를 유지합니다. device를 바꾸는 press는 그전에 눈에 보이게 focus되지 않았던 target에 절대 작용하지 않습니다.
13. **directional navigation, 그리고 모든 action에 닿을 수 있어야 한다.**
    - 모든 Reci control은 directional navigation으로 도달·조작 가능해야 합니다(shortcut 단독 경로 금지).
    - 예외(direction key를 screen action이 직접 받는 screen)는 모든 action에 키보드·게임패드 대체 key와 hint를 제공하며 `RegisterScreenInput` / `Check Screen Reachability`로 검사합니다(list entry 내부 nested control 도달 여부는 수동 확인).
    - `Tab`은 프로젝트가 `Tab Navigation`을 끄지 않는 한 Slate처럼 focus를 옮깁니다(APG 의도적 예외).
14. **안정된 presentation.**
    - entry는 persist합니다(비-가상화; 긴 list는 `ListView`). motion은 프레임 레이트 독립적이며 motion scale을 따릅니다.
15. **작고, 쓰임이 입증된 public surface.**
    - Blueprint 공개 요소, 게임 호출 C++ entry point(`IReciScreenInput`, `SetEventTimeResolver`), `ReciCommonUIWidgets`용 extension point는 모두 사용처·문서·테스트를 가지며 작업당 방법 하나만 지원합니다.
    - 내부 배관은 `"Internal"` 주석 + 가능하면 `friend`/`private`으로 두고 `ReciCommonUIWidgets`는 Internal member를 쓰지 않습니다. 첫 릴리스에 미사용/legacy API는 없습니다.

---

## 누가 무엇을 소유하는가

| Owner | 소유하는 것 |
| --- | --- |
| **Core (`ReciCommonUI`)** | list semantics(item 수명, selection mode, driven item, focus return, confirm 순서) · input preprocessor(Slate hit path pointer target, capture, hover/leave notice, repeat·release 경로, non-activatable popup layer, screen-input dispatch, stick deflection handler·dominant axis) · style slot focus visual · hint key choice · `Reci UI Input Data` 아래 player별 navigation config · scrolling·motion·motion scale · emphasis protocol(0–1) · `Looping Entries` copy 및 looping viewport hook |
| **ReciCommonUIWidgets** | core public API 위의 presentation form: carousel centring·looping, advanced list의 두 번째 presentation, two-level list, 이후 form(marquee text, counting number 등) |
| **게임** | 모든 layout·style·Widget Blueprint · 데이터와 semantic ID · list role · screen key·정책·등록 · [프로젝트 설정](#프로젝트-설정) · screen lifecycle과 Back flow · seam 연결 · player motion 선호 저장·적용 · accessibility label |
| **CommonUI** | activation·stack·modality · input mode · layer 간 focus restoration · screen Input Mapping 적용 · click·Back action · button `Triggering Input Action`과 persistent binding · Bound Action Bar · style · input-method detection |
| **Enhanced Input** | binding, remapping, 저장 · action의 key |
| **Slate** | focus · hit path · key·stick의 direction 변환 · Reci control 밖 navigation · native accessibility |

---

## 화면 구조

Reci를 쓰는 UI는 **Composer → Screen → 공용 widget·data → ReciCommonUI**의 네 layer로 구성하며, 데모가 이 구조를 따릅니다. **참조는 위에서 아래로만 향하고**, 아래 layer는 event dispatcher로 의도만 알립니다.

```mermaid
flowchart TB
  Level["Level Blueprint (BeginPlay: Composer 생성 및 Input Mode 설정)"] --> Composer["Composer (CommonActivatableWidget, Auto Activate)"]
  Composer -->|"Push to Stack"| Screen["Screen (ReciActivatableWidget, Auto Activate Off)"]
  Composer -->|"Push to ModalStack"| Modal["Modal Dialog (ReciActivatableWidget, Is Modal)"]
  Screen -.->|"On... Dispatcher (요청)"| Composer
  Modal -.->|"On Closed Dispatcher (결과)"| Composer
  Screen --> Shared["공용 Widget · Data (ReciFocusStyleButtonBase / UserWidget / UObject)"]
  Shared --> Reci["ReciCommonUI / ReciCommonUIWidgets (C++)"]
```

| Layer | 부모 class | 맡는 것 | 하지 않는 것 |
| --- | --- | --- | --- |
| **Composer** | `CommonActivatableWidget` (**Auto Activate** ✓) | map마다 하나. UI input mapping 추가, `Stack`과 그 위의 `ModalStack`(`Common Activatable Widget Stack`), `Construct`에서 첫 Screen push, Screen의 `On…` dispatcher 연결, modal push, map 이동 | Screen 안의 layout과 list 조작 |
| **Screen** | `ReciActivatableWidget` (Auto Activate 꺼짐) | 한 화면의 표시, 입력, 초기 focus. 다음 행동은 `On…` dispatcher로 요청 | Composer나 다른 Screen 참조, map 열기, modal push |
| **공용 widget·data** | button은 `ReciFocusStyleButtonBase`, 표시용은 `UserWidget`, data는 `Object` | list entry, button, hint와 그 item data | Screen 참조, **`CommonActivatableWidget` 상속 금지** |
| **ReciCommonUI** | C++ | list, scrolling, carousel, focus, screen input, key hint의 공통 동작 | 게임 module 참조 |

### 계층 규칙

- **진입점**: Level Blueprint `BeginPlay`에서 Composer 생성 → viewport 추가 → input mode 설정. Screen은 `Stack`이 activate하므로 Auto Activate를 끕니다.
- **초기 focus**: Screen과 dialog는 `ReciActivatableWidget`을 상속하고 Class Defaults > Interaction > **Desired Focus Widget**으로 첫 focus를 지정합니다. `ReciActivatableWidget`은 Screen 안의 보이고 enabled인 control이 이미 focus를 쥐고 있으면 override 없이 그 focus를 유지합니다([InputRouting.md, Focus 배치](InputRouting.md#focus-배치-reciactivatablewidget)). 시작 focus가 target과 다른 Screen은 `Construct`에서 시작 control에 focus를 줍니다.
- **하위 page 통신**: Screen 안의 page(`UserWidget`)도 dispatcher로 요청하고, Screen이 같은 이름의 자기 dispatcher로 중계합니다. Composer는 결과를 Screen의 function으로 돌려줍니다.
- **Is Modal dialog**: Composer가 `ModalStack`에 push합니다. CommonUI가 `Is Modal` widget을 별도 root로 두므로 열려 있는 동안 아래 Screen은 activated 상태로 남지만 입력을 받지 않고 Reci hint는 key를 숨깁니다.
- **공용 widget의 `CommonActivatableWidget` 상속 금지**: Reci는 widget의 소속 screen을 가장 가까운 `CommonActivatableWidget`으로 찾으므로, entry가 이를 상속하면 activate된 적 없는 entry를 자기 screen으로 착각합니다.
- **데모 흐름**: `DemoMap` → `WBP_DemoComposer` → `WBP_DemoScreen`(tab + page 6개) & `WBP_DemoConfirmModal` → `Widgets`, `Data`. Modal page의 Open dialog → `On Dialog Requested`(page → Screen → Composer) → `ModalStack` push → `On Closed` → Screen `Show Dialog Choice`.
- **대규모 확장**: split-screen이나 modular UI가 필요하면 Composer를 Lyra의 Primary Game Layout처럼 player별 root layout + 이름 붙은 layer stack으로 확장할 수 있습니다.

---

## 프로젝트 설정

| 구분 | 위치 | 설정값 & 이유 |
| --- | --- | --- |
| **필수** | Engine > General Settings > Default Classes | **Game Viewport Client Class** = `CommonGameViewportClient`(또는 subclass). CommonUI가 button key·Back·persistent binding을 routing하고 Menu mode 미처리 key를 차단. |
| **필수** | Game > Common Input Settings > Input | **Input Data** = click·Back·4방향 navigation action을 갖춘 **`Reci UI Input Data`**(`ReciUIInputData`), **Enable Enhanced Input Support** ✓. player별 Slate navigation이 Enhanced Input mapping을 따름. |
| **필수** | Engine > User Interface > Focus | **Render Focus Rule** = `Never`. style이 그리는 focus 위에 Slate 사각형이 겹치지 않도록 차단. |
| **필수** | `Config/DefaultEngine.ini` (`[ConsoleVariables]`) | **`CommonUI.ShouldVirtualAcceptSimulateMouseButton=0`**. 켜져 있으면 게임패드 Accept가 cursor 위치 click으로 변환되어 키보드·마우스 직후 첫 Accept가 유실됨. |
| **선택** | Plugins > Reci Common UI > Navigation | **Tab Navigation**(기본값 켜짐; 끄면 모든 player 적용), **[Stick Dominant Axis](InputRouting.md#sticks)**(기본값 켜짐). Reci config 설치 중에만 적용되며 local player 생성 시 로드. |
| **선택** | Plugins > Reci Common UI > Motion | **Default Motion Scale**([Controls.md, Motion](Controls.md#motion)). |
| **C++ 전용** | `.Build.cs` | widget을 쓰는 C++ module은 `ReciCommonUIWidgets`에 의존(Blueprint는 불필요). |

> [!NOTE]
> - **Mapped Keys Replace Default Keys**(기본값 켜짐): 켜면 mapped key가 해당 device 종류(키보드/게임패드)의 Slate default key를 대체, 끄면 default key에 추가. 마우스 버튼·터치는 절대 navigation key가 아닙니다.
> - 다른 Input Data를 쓰면 navigation·click·Back을 Slate에 맡기며, Enhanced Input support가 꺼진 `Reci UI Input Data`는 보고됩니다.
> - Reci는 opt-in이 요구하는 동안에만 player의 navigation config를 교체하고 그 뒤에 복원합니다.

---

## 목표가 아닌 것

- 웹 ARIA나 WCAG 준수, 또는 screen reader 지원(별도 감사 필요)
- bundled key icon(controller data가 없으면 게임패드 구별 불가 → 게임패드 이름은 XInput 기준)
- Reci가 아닌 button에 대해 CommonUI가 고르는 hint에서 key를 빼는 것(그 hint는 hover 때 click action을 보이며, 거기 놓인 `Reci Mapped Key Text`는 받은 key를 모두 표시)
- button hint에 대한 Reci의 opt-out(CommonUI flag 적용)
- style preset이나 theme(데모의 Material 3 스타일은 Reci 코드가 읽지 않는 예시)
- CommonUI의 screen lifecycle 대체, 또는 Widget Blueprint 생성·재작성
- virtualized list
- 첫 릴리스 전에 제거된 API를 위한 shim

---

## Known deviations

각 deviation은 고쳐야 하며, 고치면 이 목록에서 뺍니다.

- **Public surface (원칙 15)**: coordinator의 pointer와 wheel routing(hit-path target, hover isolation, click을 취소하는 drag나 capture loss, control 위의 wheel)에는 automation test가 없습니다. Slate가 harness의 virtual window를 hit-test하지 않으므로 [수동 QA](../Operations/Testing.md#수동-qa-매트릭스-pie)로 검증합니다.

---

## 데모

`Plugins/ReciCommonUI/Content/Demo/DemoMap`과 `DemoInputData`(`Reci UI Input Data`). tab으로 나뉜 page 여섯 개:

| 탭 | 검증·시연 기능 |
| --- | --- |
| **Lists** | −/+ button, Left/Right, 옆 방향 drag로 value가 바뀌는 entry + 자기 key를 가진 button (`Reset`) |
| **Choices** | text·enum dropdown + device마다 고정된 key-binding row |
| **Carousel** | selected card가 커지는 looping carousel |
| **Grid** | tile을 Accept나 click으로 toggle하는 Multi selection `Reci Tile Box` |
| **Modal** | 자기 Back handler인 `Is Modal` dialog(`WBP_DemoConfirmModal`) — Composer가 `ModalStack`에 push |
| **Two-Level** | child carousel을 가진 카테고리 — `On Confirmed`가 `(부모, 자식)` 쌍 표시 |
