import { withMermaid } from 'vitepress-plugin-mermaid'

export default withMermaid({
  title: 'Reci Common UI',
  description: 'CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인',
  base: '/ReciCommonUI/',
  lang: 'ko-KR',
  cleanUrls: true,
  ignoreDeadLinks: [
    /^\.\.\/\.\.\/Plugins\//,
    /^https?:\/\/localhost/
  ],

  themeConfig: {
    siteTitle: 'Reci Common UI',

    nav: [
      { text: 'Getting Started', link: '/getting-started/overview', activeMatch: '/getting-started/' },
      { text: 'Concepts', link: '/concepts/architecture', activeMatch: '/concepts/' },
      { text: 'Components', link: '/components/overview', activeMatch: '/components/' },
      { text: 'Reference', link: '/SPEC.ko', activeMatch: '/(SPEC|DESIGN|Operations)' }
    ],

    sidebar: [
      {
        text: 'Getting Started',
        collapsed: false,
        items: [
          { text: 'Overview', link: '/getting-started/overview' },
          { text: 'Installation', link: '/getting-started/installation' },
          { text: 'Quickstart (가이드)', link: '/Guide.ko' }
        ]
      },
      {
        text: 'Core Concepts',
        collapsed: false,
        items: [
          { text: 'Architecture', link: '/concepts/architecture' },
          { text: 'Input Layer', link: '/concepts/input-layer' },
          { text: 'Focus & Modality', link: '/concepts/focus-and-modality' },
          { text: 'Motion', link: '/concepts/motion' }
        ]
      },
      {
        text: 'Components',
        collapsed: false,
        items: [
          { text: 'Components Overview', link: '/components/overview' },
          { text: 'ReciActivatableWidget', link: '/components/activatable-widget' },
          { text: 'ReciList & Layout Box', link: '/components/list' },
          { text: 'ReciScrollBox', link: '/components/scroll-box' },
          { text: 'Button & Text Block', link: '/components/button-and-text' },
          { text: 'ReciMappedKeyText', link: '/components/mapped-key-text' },
          { text: 'ReciDropdown', link: '/components/dropdown' },
          { text: 'ReciCarouselScrollBox', link: '/components/carousel' },
          { text: 'ReciAdvancedList', link: '/components/advanced-list' },
          { text: 'ReciTwoLevelList', link: '/components/two-level-list' }
        ]
      },
      {
        text: 'Reference',
        collapsed: false,
        items: [
          { text: '구현 스펙 (SPEC.ko)', link: '/SPEC.ko' },
          { text: '설계 원칙 (DESIGN)', link: '/DESIGN' },
          { text: '테스트 · 트러블슈팅', link: '/Operations' },
          { text: 'Guide (English)', link: '/Guide' },
          { text: 'SPEC (English)', link: '/SPEC' }
        ]
      }
    ],

    search: {
      provider: 'local'
    },

    outline: {
      level: [2, 3],
      label: 'On this page'
    },

    socialLinks: [
      { icon: 'github', link: 'https://github.com/shjh3117/ReciCommonUI' }
    ],

    footer: {
      message: 'Released under the MIT License.',
      copyright: 'Reci Common UI for Unreal Engine 5.8'
    },

    docFooter: {
      prev: '이전 페이지',
      next: '다음 페이지'
    }
  },

  mermaid: {}
})
