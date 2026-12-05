# ALQ-AI Deck Engine

One slide system for every ALQ-AI workshop. Plain HTML, CSS and JavaScript. No install, no build step, and it works offline in a classroom.

## Use it in a new workshop
1. Copy `deck-engine/template.html` next to your course files, for example `my-workshop/day1/index.html`.
2. Fix the two paths in its `<head>` so they point to `deck-engine/deck.css` and `deck-engine/deck.js`.
3. Write one `<section class="slide">` per slide. Open the file in Chrome or Edge.

```html
<section class="slide" data-part="Part 1 · The idea" data-src="[1][2]" data-title="What is AI?">
  <div class="kicker" data-anim="fade">Start simple</div>
  <h2 data-anim="up">What is <em>AI</em>?</h2>
  <div class="card step" data-anim="up">Shown when you press →</div>
  <aside class="notes">What the trainer says. Shown only in presenter view.</aside>
</section>
```

The engine adds the logo, the part label, the footer with sources, and the slide number automatically.

## Motion
| Write this | What happens |
|---|---|
| `data-anim="up"` · `fade` · `left` · `right` · `zoom` · `pop` | The element animates in when the slide opens |
| `data-anim="draw"` on an `<svg>` or `<g>` | Its lines draw themselves |
| `data-delay="0.4"` | Waits 0.4 s before animating |
| `class="step"` | Hidden until the presenter presses → (build step by step) |
| `class="loop pulse"` · `blink` · `glow` · `spin` | Keeps moving while the slide is on screen |
| SVG `<animateMotion>` / `<animate>` | Moving dots, waves and packets. They restart each time the slide opens and pause when it is hidden |

All motion switches off when the computer is set to reduce motion (`prefers-reduced-motion`).

## Keys while presenting
`→` / `Space` next · `←` back · `O` overview · `P` presenter view (notes, next slide, timer) · `F` fullscreen · `B` black screen · type `12` then `Enter` to jump to slide 12 · `?` help.
For presenter view on two screens, open the deck twice, press `P` in one window, and show the other on the projector. The two windows stay in sync.

## PDF
Press `Ctrl+P`, choose **Save as PDF**, and set margins to **None**. Each slide prints as one 1920×1080 page, with every step and animation shown in its final state.

## Brand
Colours, fonts and the logo are in section 1 of `deck.css` and in `brand/`. Change them there once, and every deck updates.
