/* ALQ-AI Deck Engine add-on · 3D turntables and sprite animations (no libraries).
   Markup:
     <div class="turntable" data-sprite="sprites/mpu6050-turn.webp" data-frames="36" data-cols="6"
          data-spin="20" style="width:520px;height:520px"></div>
       data-spin  = frames per second while the slide is active (0 = still); drag to rotate.
     <div class="spriteplay" data-sprite="imu-tilt.webp" data-frames="48" data-cols="8" data-fps="12"></div>
       plays a looping animation; dispatches 'spriteframe' (detail.frame) on the element each frame.
   Print / reduced motion: shows data-print-frame (default 4) without motion.
   Load after deck.js:  <script src="../../../deck-engine/turntable.js"></script> */
(() => {
  const css = `.turntable,.spriteplay{position:relative;background-repeat:no-repeat;touch-action:none;user-select:none}
.turntable{cursor:grab}.turntable:active{cursor:grabbing}
.turntable .tt-hint{position:absolute;left:50%;bottom:-6px;transform:translateX(-50%);font:700 18px Plex,Arial,sans-serif;color:var(--mute,#5E6F92);background:rgba(255,255,255,.85);border-radius:20px;padding:4px 14px;white-space:nowrap;pointer-events:none}
@media print{.turntable .tt-hint{display:none}}`;
  const st = document.createElement('style'); st.textContent = css; document.head.appendChild(st);
  const still = () => document.body.classList.contains('nomotion') || matchMedia('(prefers-reduced-motion: reduce)').matches;

  function setup(el, mode) {
    const N = +el.dataset.frames || 36, C = +el.dataset.cols || 6, R = Math.ceil(N / C);
    el.style.backgroundImage = `url("${el.dataset.sprite}")`;
    el.style.backgroundSize = `${C * 100}% ${R * 100}%`;
    let f = +(el.dataset.printFrame || 4) % N, acc = 0, last = 0, raf = 0, drag = null;
    const show = i => {
      f = ((Math.round(i) % N) + N) % N;
      el.style.backgroundPosition = `${(f % C) / (C - 1 || 1) * 100}% ${Math.floor(f / C) / (R - 1 || 1) * 100}%`;
      el.dispatchEvent(new CustomEvent('spriteframe', { detail: { frame: f, frames: N } }));
    };
    show(f);
    const fps = mode === 'play' ? (+el.dataset.fps || 12) : (+el.dataset.spin || 0);
    const slide = el.closest('.slide');
    const tick = t => {
      raf = requestAnimationFrame(tick);
      if (!last) { last = t; return; }
      const dt = (t - last) / 1000; last = t;
      if (drag || still() || !fps) return;
      acc += dt * fps; if (acc >= 1) { show(f + Math.floor(acc)); acc %= 1; }
    };
    const start = () => { if (!raf) { last = 0; raf = requestAnimationFrame(tick); } };
    const stop = () => { cancelAnimationFrame(raf); raf = 0; };
    if (slide) {
      new MutationObserver(() => slide.classList.contains('active') ? start() : stop()).observe(slide, { attributes: true, attributeFilter: ['class'] });
      if (slide.classList.contains('active')) start();
    } else start();
    if (mode === 'turn') {
      if (!el.querySelector('.tt-hint')) { const h = document.createElement('div'); h.className = 'tt-hint'; h.textContent = '⟲ drag to rotate'; el.appendChild(h); }
      ['click', 'keydown'].forEach(ev => el.addEventListener(ev, e => e.stopPropagation()));
      el.addEventListener('pointerdown', e => { e.stopPropagation(); drag = { x: e.clientX, f }; el.setPointerCapture(e.pointerId); });
      el.addEventListener('pointermove', e => { if (drag) show(drag.f - (e.clientX - drag.x) / 12); });
      el.addEventListener('pointerup', () => { drag = null; });
    }
    el._show = show;
    addEventListener('beforeprint', () => show(+(el.dataset.printFrame || 4)));
  }
  const init = () => {
    document.querySelectorAll('.turntable[data-sprite]').forEach(el => setup(el, 'turn'));
    document.querySelectorAll('.spriteplay[data-sprite]').forEach(el => setup(el, 'play'));
  };
  document.readyState === 'loading' ? addEventListener('DOMContentLoaded', init) : init();
})();
