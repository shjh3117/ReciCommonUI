# 확장 기준 · 진단 보고 · 엔진 접점

> **문서 체계**: [Docs 허브](../README.md) · [설계 허브 (`DESIGN.md`)](DESIGN.md) · [입력 라우팅](InputRouting.md) · [컨트롤 동작](Controls.md) · **확장 · 보고 (`Extending.md`)**

이 문서는 새 위젯이나 입력 기능을 추가할 때 **어느 모듈/레이어에 둘지 판단하는 기준**, **오류 보고 규칙**, 그리고 **Unreal Engine 업그레이드 시 점검해야 할 내부 접점**을 정리합니다.

---

## 새 위젯이 들어갈 곳

```mermaid
flowchart TD
  Start["새 위젯 / UI 기능 요구사항"] --> Q1{"단순 외형 · 스타일 · 게임 전용 규칙?"}
  Q1 -->|Yes| Game["게임의 Widget Blueprint / Game 모듈"]
  Q1 -->|No| Q2{"interaction model · input layer · extension point 없이는\n구현 불가능한 핵심 동작?"}
  Q2 -->|Yes| Core["ReciCommonUI (Core)\n(위젯 특화 지식 대신 extension point 추가)"]
  Q2 -->|No| Widgets["ReciCommonUIWidgets (선택 모듈)\n(Core public API만 사용, 외형은 Blueprint)"]
```

- **Core (`ReciCommonUI`)**: interaction model이나 input layer가 그것 없이는 불완전할 때(list semantics, layout host, plain viewport, routing, hint, popup·dropdown, motion, extension point인 emphasis protocol·loop hook·viewport hook).
- **ReciCommonUIWidgets**: list나 screen이 그것 없이도 완결되는 하나의 presentation form일 때(carousel과 그 looping, advanced list, two-level list, marquee text, counting number). 외형은 여전히 Blueprint의 것입니다([DESIGN.md 원칙 7](DESIGN.md#원칙)).
- **게임의 Widget Blueprint**: 그것이 외형일 때. style preset은 widget이 아닙니다.
- **Extension Point 원칙**: core가 widget을 동작시키기 위해 그 widget을 알아야 한다면, 그 지식이 아니라 빠진 **extension point**를 추가합니다.

---

## 새 입력 기능이 들어갈 곳

| 필요한 입력 유형 | 사용할 메커니즘 | 핵심 조건 & 주의 사항 |
| --- | --- | --- |
| **button 자신의 key** (Apply, Reset) | CommonUI `Triggering Enhanced Input Action` | focus된 widget이 남긴 key를 active layer·맞는 Input Mode(기본 Menu)에서 실행. screen action이 아님(screen Input Mapping에도 있으면 `HandleReciScreenAction`에서 `false` 반환) |
| **screen이 button 대신 해석하는 key** (Back, timed press) | screen의 CommonUI Back 또는 screen action + button의 `Hint Input Action` | button을 click하기만 하는 key를 `Hint Input Action` + screen branch 조합으로 만들지 말 것 |
| **focus 무관 screen 전용 key** (원격 list drive, key-down 타이밍 측정) | `IReciScreenInput` + `RegisterScreenInput` / `UnregisterScreenInput` | stock routing으로 불가능한 경우에만 사용([InputRouting.md](InputRouting.md#screen-action-ireciscreeninput)) |
| **Raw key capture** (key-binding editor) | `HandleReciScreenKey` + `IsCapturingReciScreenKeys` | screen action·focus navigation보다 먼저 수신(열린 popup Back이 여전히 최우선) |
| **dialog 동안 멈춰야 하는 것** | CommonUI layer (`ModalStack` push 또는 nested `Is Modal`) | Reci 자체 dialog modality 없음. CommonUI active root 규칙 그대로 준수 |
| **screen 활성화·장치 변경 시 focus 배치** | `UReciActivatableWidget` + `Desired Focus Widget` | 기본 override 불필요(동적 target만 `Get Desired Focus Target` override) |
| **모든 dialog 아래에서도 동작하는 key** (볼륨 등) | CommonUI persistent binding (`Is Persistent Binding` / `bIsPersistent`) | Reci와 focus된 widget이 거절한 뒤 실행; 어떤 dialog도 가리지 않는 layout에 배치 |

---

## 보고

Reci가 처리할 수 없는 구성은 그것을 보는 가장 이른 곳에서 **한 번** 보고됩니다.

- **보고 경로**:
  1. **Blueprint compiler binding/placement 검사** (`ValidateCompiledWidgetTree`)
  2. **Validity query** (`Is Configuration Valid`, `Check Screen Reachability`)
  3. **`LogReciCommonUI` 1회 경고** (`ReciReport.h`의 `RECI_WARN_ONCE` / `RECI_ERROR_ONCE`)
- **원칙**: shipping build를 절대 크래시시키지 않으며, 잘못된 구성을 절대 조용히 맞춰주거나 무시하지 않습니다.
- 각 경고 토픽의 원인과 해결법은 [Troubleshooting.md](../Operations/Troubleshooting.md)를 참고하세요.

---

## UE 엔진 업그레이드 점검 접점 (UE 5.8 기준)

Unreal Engine 마이너/메이저 버전을 올릴 때 아래 5곳의 엔진 내부 동작 변경 여부를 가장 먼저 확인한 뒤 [전체 자동화 테스트](../Operations/Testing.md#자동화-테스트-실행)를 돌립니다.

1. **`FActivatableTreeRoot::HandleInputMethodChanged` & `FocusLeafmostNode()`** (`UIActionRouterTypes.cpp`): 입력 장치 변경 시 `GetDesiredFocusTarget()` 호출 및 `AutoRestoreFocus` 우선순위 변경 여부.
2. **`UWidget::SetUserFocus()`** (`Widget.cpp`): 이미 포커스된 위젯에 대해 `DelayedSlateOperations.SetUserFocus`를 예약하는 동작 변경 여부.
3. **`UCommonButtonInternalBase::RebuildWidget()`** (`CommonButtonBase.cpp`): `SCommonButton`이 여전히 `UCommonButtonInternalBase`의 `SBox` 직계 자식인지 확인(`ReciFocusUtils::FindFocusedWidget`).
4. **`FCommonInputPreprocessor` 등록 버킷** (`CommonInputSubsystem.cpp`): 여전히 `EInputPreProcessorType::PreGame`에 등록되어 `FReciFocusSnapshotProcessor(PreGame, Priority 0)`와 `FReciInputFocusProcessor(Game, Index 0)` 사이에 위치하는지 확인.
5. **`UCommonInputSubsystem::OnInputMethodChanged` 프로퍼티명 및 브로드캐스트 순서** (`CommonInputSubsystem.h/.cpp`): `OnInputMethodChangedNative` 직후 `OnInputMethodChanged`가 실행되는지 확인.
