# Design system: DSA Pattern Visualizer

## Direction
One student, at a desk, doing a dry run and then writing the program from memory. It should feel like an exercise book or a blackboard: calm, exact, readable for hours. The step being explained is always the focal point.

**Signature:** the dry run itself. Fixed trace colours, the step sentence, pointer chips under cells, and in Chalkboard the hand-drawn cells and wooden ledge.

## Themes
All colours live in `src/app/themes.css`. Components never use hex values or Tailwind palette colours (`emerald-400`, `text-black`).

| Class on `<html>` | Name | Accent |
|---|---|---|
| `light` | Paper | violet ink `#6a3fd0` |
| `dark` (default) | Midnight | violet `#a17bfa` |
| `chalk` | Chalkboard | chalk yellow `#f4d873` |

- `dark:` variants also apply to `chalk`.
- A new theme needs every variable that `.dark` sets, an entry in `providers.tsx` and one in `theme-menu.tsx`.
- `.paper` is an alias of light, used for the swatch in the theme menu.

## Colour roles
| Token | Meaning |
|---|---|
| `read` | value being looked at |
| `write` | value being written, a return, a warning |
| `done` | value just changed, test true, success, learned |
| `call` | function on the call stack |
| `miss` | test false, error |
| `--p0` to `--p7` | pointer and index names, with `--chip-ink` for text on them |
| `primary` / `--acc` | the one accent: main action, selected tab, links |
| `topic` | a topic's own hue. Icons, progress and the tip line only, never buttons. Set `--hue` inline and add the class `topic` |

Text contrast is at least 4.5:1 in all three themes.

## Type
- Headings: `font-display` (Space Grotesk; Kalam in Chalkboard)
- Reading: Atkinson Hyperlegible Next, chosen because 0/O and 1/l/I are easy to tell apart
- Code, values, counts: JetBrains Mono, with `tabular-nums` for numbers that change
- Step title 20px/600, step detail 14px mono, source line 12px muted

## Depth, spacing, shape
- Borders only. No glows or card shadows; only popovers lift.
- Order of surfaces: `background`, `card`, `popover`. Inputs use `field`, which is inset.
- 4px base. Tool panels 12 to 16px, page sections 56px apart.
- Radius: 10px controls and cells, 12 to 18px panels. Value cells carry the class `cell`, main bars the class `ledge`.

## Patterns
- Player controls: 36px, 40px on phones; Play 44px round and filled
- Dropdowns: `Pick` in `components/site/pick.tsx`, never a native `<select>`
- Buttons: `Button` variants without colour overrides; one `default` button per tool bar
- Topic row on Home: 44px icon, name, 4px progress bar, count
- Lists of topics follow the three folders of `DSA Theory and Algorithms`

## Motion
- GSAP for values that move or swap (0.4 to 0.5s), Motion for layout and tabs (springs)
- Only transform and opacity where possible; respect `prefers-reduced-motion`

## Before finishing a UI change
Check all three themes at 1440px and 375px, then run `npm run test:views`.
