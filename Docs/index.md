# Reci Common UI

## Introduction

**Reci Common UI**는 CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인입니다.  
그 중심은 화면 안의 입력을 받을 곳을 다시 정하는 **입력 레이어**입니다.

![Reci Common UI 데모 Lists 페이지](./Images/demo.png)

Unreal Engine의 기본 CommonUI와 Enhanced Input 위에 바로 얹어 쓸 수 있는 프로덕션 컴포넌트와 메뉴 설계 구조를 함께 제공하며, 게임 고유의 비주얼과 스타일은 Widget Blueprint에서 자유롭게 커스터마이징할 수 있습니다.

---

## Main Features

<div class="reci-feature-table">
  <div class="reci-feature-head">Core Unit</div>
  <div class="reci-feature-head">Description</div>

  <div class="reci-feature-cell">
    <span class="reci-tip" tabindex="0">
      Input Coordinator &amp; Contracts <span class="reci-tip-icon">&lt;/&gt;</span>
      <span class="reci-tip-popup">FReciInputFocusCoordinator<br>IReciInputFocusTarget · IReciScreenInput<br>IsKeyTakenBefore · SetEventTimeResolver</span>
    </span>
  </div>
  <div class="reci-feature-cell">
    프로세스 전역 온디맨드 전처리기 하나로 팝업 · 스크린 키 캡처 · 스크린 액션 · 포커스된 컨트롤의 입력 목적지를 결정하고, 키 힌트에 선점 키 정보를 제공합니다.
  </div>

  <div class="reci-feature-cell">
    <span class="reci-tip" tabindex="0">
      LocalPlayer Subsystems &amp; Settings <span class="reci-tip-icon">&lt;/&gt;</span>
      <span class="reci-tip-popup">UReciEnhancedInputNavigationSubsystem<br>UReciMotionSubsystem · UReciUIInputData<br>UReciCommonUISettings · FReciFloatMotion · FReciInertiaMotion</span>
    </span>
  </div>
  <div class="reci-feature-cell">
    플레이어별 Enhanced Input 매핑을 Slate 내비게이션과 스틱 주축 제한에 반영하고, 프레임 독립 보간·관성과 플레이어별 모션 스케일을 관리합니다.
  </div>

  <div class="reci-feature-cell">
    <span class="reci-tip" tabindex="0">
      Core CommonUI Widget Extensions <span class="reci-tip-icon">&lt;/&gt;</span>
      <span class="reci-tip-popup">UReciActivatableWidget · UReciList<br>UReciVerticalBox · UReciHorizontalBox · UReciTileBox<br>UReciScrollBox · UReciFocusStyleButtonBase<br>UReciMappedKeyText · UReciDropdownBase · UReciTextBlock</span>
    </span>
  </div>
  <div class="reci-feature-cell">
    CommonUI 위젯을 직접 확장해 장치 전환 시 무오버라이드 포커스 유지, 엔트리 내부 컨트롤까지 포커스되는 리스트, 동적 키 힌트, 팝업 레이어 드롭다운을 제공합니다.
  </div>

  <div class="reci-feature-cell">
    <span class="reci-tip" tabindex="0">
      Extended Presentation Widgets <span class="reci-tip-icon">&lt;/&gt;</span>
      <span class="reci-tip-popup">UReciCarouselScrollBox · UReciAdvancedList<br>UReciTwoLevelListBase · UReciTwoLevelItemBase<br>IReciTwoLevelEntry · IReciListEntryEmphasis</span>
    </span>
  </div>
  <div class="reci-feature-cell">
    Core Public API와 확장 포인트만으로 구현된 루핑 캐러셀, 이중 프레젠테이션 리스트, 직교 2단계 리스트를 제공합니다.
  </div>
</div>

---

## How to Use These Docs

문서는 왼쪽 사이드바에서 네 가지 영역으로 탐색하거나 상단 `Ctrl+K`로 검색할 수 있습니다.

- **Getting Started**: 플러그인 설치, 필수 프로젝트 설정, 처음부터 메뉴 화면 하나를 완성하는 단계별 튜토리얼입니다.
- **Core Concepts**: 4계층 화면 구조, 입력 라우팅 레이어, 포커스·모달리티, 프레임 독립 모션의 동작 원리를 설명합니다.
- **Components**: 구현된 전체 컴포넌트 목록([Components Overview](./components/overview))과 각 위젯의 조립 방법·API를 다룹니다.
- **Reference**: 구현 스펙(`SPEC.ko`), 설계 원칙(`DESIGN`), 빌드·자동화 테스트·트러블슈팅(`Operations`) 레퍼런스입니다.

### Pre-requisite Knowledge

- Unreal Engine 5.8 (C++ 프로젝트, Visual Studio 2022)
- CommonUI 및 Enhanced Input 기본 개념

---

## Next Steps

- [Installation](./getting-started/installation) — 플러그인 복사 및 필수 프로젝트 설정 4가지
- [Components Overview](./components/overview) — 구현된 전체 컴포넌트 한눈에 보기
- [Quickstart (가이드)](./Guide.ko) — 빈 프로젝트에서 첫 메뉴 화면 만들기
