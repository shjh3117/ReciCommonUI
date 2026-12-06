# Components Overview

Reci Common UI는 게임 메뉴 제작에 필요한 핵심 컴포넌트(`ReciCommonUI`)와 선택 프레젠테이션 컴포넌트(`ReciCommonUIWidgets`)를 제공합니다.  
모든 컴포넌트는 키보드, 게임패드, 마우스, 터치를 동일한 입력 모델로 지원합니다.

---

## General `3`

<div class="reci-card-grid">
  <a class="reci-card" href="./button-and-text">
    <div class="reci-card-title"><span>ReciFocusStyleButtonBase</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">CommonUI Style로 포커스 외곽선과 키 커서를 표현하는 버튼·엔트리 기본 클래스</div>
  </a>
  <a class="reci-card" href="./mapped-key-text">
    <div class="reci-card-title"><span>ReciMappedKeyText</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">현재 입력 장치의 바인딩을 글리프나 짧은 이름으로 표시하는 동적 키 힌트</div>
  </a>
  <a class="reci-card" href="./button-and-text#recitextblock">
    <div class="reci-card-title"><span>ReciTextBlock</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">최대 줄 수(Max Lines)를 제한할 수 있는 Common Text</div>
  </a>
</div>

## Layout `4`

<div class="reci-card-grid">
  <a class="reci-card" href="./list#layout-hosts">
    <div class="reci-card-title"><span>ReciVerticalBox</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">세로 방향 리스트 배치 및 상하 방향키 내비게이션 호스트</div>
  </a>
  <a class="reci-card" href="./list#layout-hosts">
    <div class="reci-card-title"><span>ReciHorizontalBox</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">가로 방향 리스트 배치 및 좌우 방향키 내비게이션 호스트</div>
  </a>
  <a class="reci-card" href="./list#layout-hosts">
    <div class="reci-card-title"><span>ReciTileBox</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">2D 격자 배치 및 상하좌우 내비게이션 호스트</div>
  </a>
  <a class="reci-card" href="./scroll-box">
    <div class="reci-card-title"><span>ReciScrollBox</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">프레임 독립 보간·관성 스크롤과 교차축 드래그 입력을 지원하는 뷰포트</div>
  </a>
</div>

## Navigation & Screens `3`

<div class="reci-card-grid">
  <a class="reci-card" href="./activatable-widget">
    <div class="reci-card-title"><span>ReciActivatableWidget</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">입력 장치가 바뀌어도 화면 안의 유효한 포커스를 유지하는 Screen·Dialog 기본 클래스</div>
  </a>
  <a class="reci-card" href="../concepts/input-layer#reciuiinputdata">
    <div class="reci-card-title"><span>ReciUIInputData</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">플레이어별 Enhanced Input 매핑을 Slate 내비게이션·Accept·Back에 연결</div>
  </a>
  <a class="reci-card" href="../concepts/input-layer#screen-input-raw-key-capture">
    <div class="reci-card-title"><span>IReciScreenInput</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">포커스 무관 스크린 단축키·타이밍 입력·Raw 키 캡처 인터페이스</div>
  </a>
</div>

## Data Display & Lists `4`

<div class="reci-card-grid">
  <a class="reci-card" href="./list">
    <div class="reci-card-title"><span>ReciList</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">엔트리를 재활용하지 않아 항목 안의 컨트롤까지 포커스를 받는 Persistent 리스트</div>
  </a>
  <a class="reci-card" href="./carousel">
    <div class="reci-card-title"><span>ReciCarouselScrollBox</span><span class="reci-card-badge">Widgets</span></div>
    <div class="reci-card-desc">선택 항목을 중앙에 정렬하고 무한 루핑을 지원하는 캐러셀</div>
  </a>
  <a class="reci-card" href="./advanced-list">
    <div class="reci-card-title"><span>ReciAdvancedList</span><span class="reci-card-badge">Widgets</span></div>
    <div class="reci-card-desc">아이템마다 일반(Normal)·강조(Main) 두 가지 위젯 디자인을 전환하는 리스트</div>
  </a>
  <a class="reci-card" href="./two-level-list">
    <div class="reci-card-title"><span>ReciTwoLevelListBase</span><span class="reci-card-badge">Widgets</span></div>
    <div class="reci-card-desc">부모 리스트와 각 행의 자식 리스트를 통합하는 Two-Level 리스트</div>
  </a>
</div>

## Data Entry & Popups `2`

<div class="reci-card-grid">
  <a class="reci-card" href="./dropdown">
    <div class="reci-card-title"><span>ReciDropdownBase</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">텍스트·Enum 옵션을 제공하고 닫힐 때 직전 포커스를 복원하는 드롭다운 버튼</div>
  </a>
  <a class="reci-card" href="./dropdown#recidropdownpopup">
    <div class="reci-card-title"><span>ReciDropdownPopup</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">드롭다운 옵션 리스트를 호스팅하고 Back 키 1단 닫기를 처리하는 팝업</div>
  </a>
</div>

## System `2`

<div class="reci-card-grid">
  <a class="reci-card" href="../concepts/motion#motion-scale-접근성-모션-축소">
    <div class="reci-card-title"><span>ReciMotionSubsystem</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">플레이어별 모션 축소·즉시 이동(Motion Scale)을 제어하는 서브시스템</div>
  </a>
  <a class="reci-card" href="../getting-started/installation#_3-선택-설정">
    <div class="reci-card-title"><span>ReciCommonUISettings</span><span class="reci-card-badge">Core</span></div>
    <div class="reci-card-desc">Tab Navigation, Stick Dominant Axis, Default Motion Scale 프로젝트 설정</div>
  </a>
</div>
