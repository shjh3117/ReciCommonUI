# Changelog

All notable changes to **Reci Common UI** are documented in this file.  
Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [0.2.0] - 2026-12-06

### Added
- `UReciActivatableWidget`: `Desired Focus Widget`을 직접 사용하면서 입력 장치 변경 시 화면 안의 유효한 포커스를 오버라이드 없이 유지하는 Screen/Dialog 기본 클래스.
- `UReciList::SetLoopingEntries`: 런타임 중 루핑 엔트리 토글 지원.
- `UReciScrollBox`: 리스트 재구성(`Set List Items`) 중에도 복원된 driven item을 뷰포트 안으로 유지하는 스크롤 복원.
- 루트 `Docs/` 플랫 단일 문서 구조(`Guide`, `SPEC`, `DESIGN`, `Operations`).
- GitHub 위키(Home, Getting Started, Feature Specification)와 영문 기본·한국어 병기 README.

### Changed
- 데모 화면(`WBP_DemoScreen`, `WBP_DemoConfirmModal`)을 `UReciActivatableWidget` + `Desired Focus Widget` 구조로 전환.

### Removed
- `UReciCommonUIBlueprintLibrary::KeepFocusOrTarget` 제거(`UReciActivatableWidget`으로 완전 대체).

## [0.1.0] - Initial Beta

### Added
- Core 모듈(`ReciCommonUI`): persistent `Reci List`, layout hosts(`Vertical`/`Horizontal`/`Tile Box`), `Reci Scroll Box`, `Reci Focus Style Button Base`, `Reci Mapped Key Text`, `Reci Text Block`, `Reci Dropdown Base`/`Popup`, `Reci UI Input Data`, `IReciScreenInput`, `Reci Motion Subsystem`.
- 선택 모듈(`ReciCommonUIWidgets`): `Reci Carousel Scroll Box`, `Reci Advanced List`, `Reci Two Level List Base`.
- 6개 탭 데모(`/ReciCommonUI/Demo/DemoMap`) 및 자동화 테스트 스위트(102개).
