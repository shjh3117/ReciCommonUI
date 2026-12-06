# ReciMappedKeyText

`UReciMappedKeyText`는 Enhanced Input Action의 **현재 입력 장치 바인딩**을 컨트롤러 글리프나 짧은 이름으로 실시간 표시하는 동적 키 힌트 위젯입니다.

---

## 핵심 기능

- **진실한 키 힌트 (Left-out keys)**: 지금 앞선 핸들러가 가로채는 키(열린 팝업 Back, 키 캡처 중인 화면, suspend되지 않은 스크린 액션, 모달 아래 비활성 루트)는 1프레임 안에 자동으로 제외합니다.
- **글리프 & 짧은 이름**: CommonUI Controller Data에 글리프가 있으면 글리프로, 없으면 `Key Name Overrides` → 내장 짧은 이름 순으로 표시합니다.
- **터치 자동 숨김 & 레이아웃 고정**: 터치 입력에서는 키바인딩 표시 행(고정 장치) 외 모든 힌트를 숨기며, 빠진 키까지 포함한 예약 폭(reserved width)을 유지해 포커스·장치 전환 시 레이아웃이 흔들리지 않습니다.

---

## 사용 패턴

- **버튼 위 키 표시**: `ReciFocusStyleButtonBase` 트리에 이름을 정확히 **`InputActionWidget`**으로 배치합니다.
- **화면 하단 힌트 줄**: `Enhanced Input Action`(+ `Additional Input Actions`)을 지정하고, `On Shows Keys Changed`에서 `Shows Keys == false`일 때 Visibility를 **`Hidden`**으로 설정해 공간을 유지합니다.
- **키바인딩 편집 행**: `Key Device`를 키보드 또는 게임패드로 고정하면 해당 장치의 모든 바인딩을 표시합니다.

::: warning `Hide When Unmapped`를 끄지 마세요
바인딩이 없는 액션은 아무것도 표시하지 않는 것이 원칙입니다. `Hide When Unmapped`를 끄면 컴파일·런타임 경고와 함께 자동으로 다시 켜집니다.
:::

---

## API

| 구분 | 멤버 |
| --- | --- |
| **Properties** | `Enhanced Input Action`, `Additional Input Actions`, `Key Device`, `Style`, `Hide When Unmapped` (✓ 유지), `Key Capture Hint`, `Key Name Overrides` |
| **Functions** | `SetEnhancedInputActions`, `ShowsKeys` |
| **Events** | `OnShowsKeysChanged` |

---

## 코드 & 데모

- **소스**: [`ReciMappedKeyText.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciMappedKeyText.h) · [`ReciMappedKeyText.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciMappedKeyText.cpp)
- **테스트**: [`ReciKeyTextTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciKeyTextTest.cpp) · [`ReciKeyHintTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciKeyHintTest.cpp)
- **데모**: `W_DemoKeyHint`, **Choices** (`WBP_DemoChoicesPage`)
