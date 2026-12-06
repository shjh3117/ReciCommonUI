# Installation

Reci Common UI를 Unreal Engine C++ 프로젝트에 설치하고 필수 프로젝트 설정을 마치는 과정입니다.

---

## Requirements

- **Unreal Engine 5.8**
- **C++ 프로젝트** (Visual Studio 2022 + **Game development with C++** 워크로드)
- **CommonUI** (`CommonInput` 포함) 및 **Enhanced Input** 플러그인 — Reci Common UI가 자동으로 활성화합니다.

::: tip Windows 경로 길이 주의
프로젝트 폴더 경로는 110자 이하(예: `C:\Projects\MyMenu`)로 두는 것을 권장합니다. 플러그인 빌드 중간 파일 경로가 260자를 넘으면 Windows 빌드가 중단될 수 있습니다.
:::

---

## 1. 플러그인 복사 및 빌드

1. 에디터를 닫고 저장소의 `Plugins/ReciCommonUI` 폴더를 프로젝트의 `Plugins/` 아래로 복사합니다.
2. `.uproject`를 열고 누락된 모듈 리빌드 창이 뜨면 **Yes**를 누릅니다.
3. **Edit > Plugins**에서 `Reci`를 검색해 **Reci Common UI**가 활성화되었는지 확인합니다.

### C++ 모듈 의존성 (선택)

Blueprint만 사용한다면 별도 설정이 필요 없습니다. C++에서 플러그인 위젯을 직접 참조하는 경우 `.Build.cs`에 모듈을 추가합니다.

```csharp
PublicDependencyModuleNames.AddRange(new string[]
{
    "ReciCommonUI",
    "ReciCommonUIWidgets" // 캐러셀·어드밴스드·2단계 리스트를 C++에서 쓸 때만
});
```

---

## 2. 필수 프로젝트 설정 (4가지)

아래 4가지는 모두 필수이며, **Viewport Client · Enhanced Input Support · Input Data** 변경 후에는 에디터를 재시작해야 합니다.

| 위치 | 설정값 |
| --- | --- |
| **Engine > General Settings > Default Classes** | `Game Viewport Client Class` = `CommonGameViewportClient` (또는 서브클래스) |
| **Engine > User Interface > Focus** | `Render Focus Rule` = `Never` |
| **Game > Common Input Settings > Input** | `Enable Enhanced Input Support` ✓<br>`Input Data` = `ReciUIInputData` Blueprint 서브클래스 |
| **`Config/DefaultEngine.ini`** | `[ConsoleVariables]` 아래 `CommonUI.ShouldVirtualAcceptSimulateMouseButton=0` |

### `ReciUIInputData` 서브클래스 설정
`ReciUIInputData`를 상속한 Blueprint를 만들고 아래 액션을 지정합니다.
- `Navigation Up / Down / Left / Right Action`
- `Enhanced Input Click Action`, `Enhanced Input Back Action`
- `Mapped Keys Replace Default Keys`는 ✓로 유지합니다.

### `DefaultEngine.ini` 추가

```ini
[ConsoleVariables]
CommonUI.ShouldVirtualAcceptSimulateMouseButton=0
```

::: warning 이 설정을 빼먹으면
기본값(`1`)에서는 게임패드 Accept가 마우스 커서 위치 클릭으로 변환되어, 키보드·마우스 조작 직후 첫 게임패드 Accept 입력이 사라집니다.
:::

---

## 3. 선택 설정

**Project Settings > Plugins > Reci Common UI**에서 프로젝트 전역 옵션을 조정할 수 있습니다.

| 설정 | 기본값 | 설명 |
| --- | :---: | --- |
| `Tab Navigation` | 켜짐 | `Tab` / `Shift+Tab`으로 포커스 이동 |
| `Stick Dominant Axis` | 켜짐 | 아날로그 스틱 입력을 더 많이 민 1축으로 제한 |
| `Default Motion Scale` | `1.0` | 플레이어별 `Motion Scale` 미설정 시 기본값 (`0.0` = 즉시 이동) |

---

## Next Steps

- [Quickstart (처음부터 메뉴 만들기)](/Guide.ko) — 스크린샷과 함께 첫 메뉴 화면 완성하기
- [Components Overview](/components/overview) — 구현된 전체 컴포넌트 살펴보기
