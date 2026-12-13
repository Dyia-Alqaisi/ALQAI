/* ============================================================
   ALQ-AI Deck Engine — deck.js  (vanilla JS, no dependencies)
   Keys: → / Space / PageDown next · ← / PageUp back · Home / End
         O overview · P presenter view · F fullscreen · B black screen
         number + Enter = go to slide · ? help
   Each slide: <section class="slide" data-part="Part 1 · The ideas"
                 data-src="[7][31]" data-title="Cloud, Edge, Hybrid"> …
                 <aside class="notes">what to say</aside></section>
   ============================================================ */
(() => {
  const deck = document.querySelector('.deck');
  const slides = [...deck.querySelectorAll(':scope > .slide')];
  const N = slides.length;
  const MAIN = slides.filter(s => !s.hasAttribute('data-appendix')).length;
  const label = i => slides[i].hasAttribute('data-appendix') ? 'Appendix' : `${i + 1} / ${MAIN}`;
  const meta = n => (document.querySelector(`meta[name="${n}"]`) || {}).content || '';
  const footerText = meta('deck-footer');
  const logo = meta('deck-logo');
  const motionOK = !matchMedia('(prefers-reduced-motion: reduce)').matches;
  let cur = 0, typed = '';

  /* ---- build the repeated chrome: top bar + footer ---- */
  slides.forEach((s, i) => {
    if (!s.querySelector('.top') && !s.hasAttribute('data-bare')) {
      const top = document.createElement('div'); top.className = 'top';
      top.innerHTML = (logo ? `<img src="${logo}" alt="ALQ-AI">` : '<span></span>') +
        `<span class="part">${s.dataset.part || ''}</span>`;
      s.prepend(top);
    }
    if (!s.querySelector('.foot') && !s.hasAttribute('data-bare')) {
      const f = document.createElement('div'); f.className = 'foot';
      f.innerHTML = `<span>${footerText}</span><span class="src">${s.dataset.src ? 'Sources ' + s.dataset.src : ''}</span><span>${label(i)}</span>`;
      s.append(f);
    }
    s.querySelectorAll('[data-delay]').forEach(e => e.style.setProperty('--d', e.dataset.delay + 's'));
  });

  /* ---- stroke lengths for "draw" animations ---- */
  const measure = () => document.querySelectorAll('[data-anim="draw"] :is(path,line,polyline,rect,circle,ellipse)').forEach(p => {
    try { p.style.setProperty('--len', Math.ceil(p.getTotalLength()) + 1); } catch (e) {}
  });

  /* ---- UI elements ---- */
  const add = (tag, id, html = '') => { const e = document.createElement(tag); e.id = id; e.innerHTML = html; document.body.append(e); return e; };
  const prog = add('div', 'deck-progress');
  const count = add('div', 'deck-count');
  const black = add('div', 'deck-black');
  const help = add('div', 'deck-help', `<div><b style="font-size:24px">ALQ-AI deck — keys</b><br>
    <kbd>→</kbd>next step / slide &nbsp; <kbd>←</kbd>back<br><kbd>O</kbd>overview of all slides<br>
    <kbd>P</kbd>presenter view (notes + timer)<br><kbd>F</kbd>fullscreen &nbsp; <kbd>B</kbd>black screen<br>
    <kbd>A</kbd>show all steps &nbsp; <kbd>R</kbd>replay slide<br><kbd>M</kbd>motion on / off<br><kbd>12</kbd>then <kbd>Enter</kbd> go to slide 12<br><kbd>Ctrl+P</kbd>print / save as PDF<br><kbd>?</kbd>close this help</div>`);
  const pres = add('div', 'deck-presenter', `<div class="clock">00:00</div><div class="nexttitle"></div><div class="nt"></div>`);
  /* click: left fifth of the screen = back, elsewhere = next (not on links, buttons or inputs) */
  addEventListener('click', e => {
    if (document.body.classList.contains('overview') || e.target.closest('a,button,input,select,textarea,label,#deck-presenter,#deck-help')) return;
    e.clientX < innerWidth * .2 ? prev() : next();
  });

  /* ---- keep the stage still: a #slide link must not scroll the page sideways
          (upcoming slides sit slightly off-stage for their entry motion) ---- */
  addEventListener('scroll', () => {
    if (!document.body.classList.contains('overview') && (scrollX || scrollY)) scrollTo(0, 0);
  });

  /* ---- scale the 1920x1080 stage to the window ---- */
  const fit = () => {
    if (document.body.classList.contains('overview')) return;
    const w = document.body.classList.contains('presenter') ? innerWidth * .64 : innerWidth;
    const s = Math.min(w / 1920, innerHeight / 1080);
    deck.style.transform = document.body.classList.contains('presenter')
      ? `scale(${s})` : `translate(-50%,-50%) scale(${s})`;
    if (document.body.classList.contains('presenter')) { deck.style.left = '24px'; deck.style.top = '24px'; deck.style.transformOrigin = '0 0'; }
    else { deck.style.left = '50%'; deck.style.top = '50%'; deck.style.transformOrigin = 'center'; }
  };

  /* ---- motion helpers ---- */
  const play = root => {
    const els = [...root.querySelectorAll('[data-anim]')].filter(e => !e.closest('.step:not(.shown)') || root.classList?.contains('step'));
    if (root.matches?.('[data-anim]')) els.unshift(root);
    els.forEach(e => { e.classList.remove('in'); void e.offsetWidth; e.classList.add('in'); });
  };
  const svgs = (s, on) => s.querySelectorAll('svg').forEach(v => {
    if (!v.pauseAnimations) return;
    if (on && motionOK && !document.body.classList.contains('nomotion')) { v.setCurrentTime(0); v.unpauseAnimations(); } else v.pauseAnimations();
  });
  const steps = s => [...s.querySelectorAll('.step')];
  const hide = e => { e.classList.remove('shown'); [e, ...e.querySelectorAll('[data-anim]')].forEach(x => x.classList.remove('in')); };
  const shownCount = s => steps(s).filter(e => e.classList.contains('shown')).length;
  const lastMain = (() => { let j = N - 1; while (j > 0 && slides[j].hasAttribute('data-appendix')) j--; return j; })();
  const hashOf = (s, i, k) => '#' + (s.id || i + 1) + (k ? '/' + k : '');

  /* ---- go to slide i (step k: 0 = none shown, -1 = all shown) ---- */
  const go = (i, k = 0, sync = true, push = true) => {
    i = Math.max(0, Math.min(N - 1, i));
    const changed = i !== cur;
    slides.forEach((s, j) => {
      s.classList.toggle('active', j === i); s.classList.toggle('past', j < i);
      if (j !== i) { svgs(s, false); s.querySelectorAll('[data-anim].in').forEach(e => e.classList.remove('in')); }
    });
    const s = slides[i], st = steps(s), show = k < 0 ? st.length : k;
    st.forEach((e, j) => j < show ? e.classList.add('shown') : hide(e));
    cur = i;
    play(s); svgs(s, true);
    prog.style.width = Math.min(100, (i + 1) / MAIN * 100) + '%';
    count.textContent = label(i) + (st.length ? `  ·  step ${show}/${st.length}` : '');
    history[changed && push ? 'pushState' : 'replaceState'](null, '', hashOf(s, i, show));
    s.dispatchEvent(new CustomEvent('slideenter', { detail: { step: show } }));
    notes();
    if (sync && chan) chan.postMessage({ i, k: show });
  };
  const next = () => {
    const st = steps(slides[cur]), hidden = st.filter(e => !e.classList.contains('shown'));
    if (hidden.length) { const e = hidden[0], k = st.length - hidden.length + 1; e.classList.add('shown'); play(e); stepUI(k); if (chan) chan.postMessage({ i: cur, k }); }
    else if (cur !== lastMain) go(cur + 1);   // the teaching sequence ends at the last main slide
  };
  const prev = () => {
    const shown = steps(slides[cur]).filter(e => e.classList.contains('shown'));
    if (shown.length) { hide(shown.at(-1)); stepUI(shown.length - 1); if (chan) chan.postMessage({ i: cur, k: shown.length - 1 }); }
    else if (cur > 0) go(cur - 1, -1);
  };

  function stepUI(k) {
    const s = slides[cur], n = steps(s).length;
    count.textContent = label(cur) + (n ? `  ·  step ${k}/${n}` : '');
    history.replaceState(null, '', hashOf(s, cur, k));
    s.dispatchEvent(new CustomEvent('slidestep', { detail: { step: k } }));
    notes();
  }
  /* ---- find a slide from a hash like #cloud-edge/2 or #5 ---- */
  const fromHash = () => {
    const [a, b] = decodeURIComponent(location.hash.slice(1)).split('/');
    let i = slides.findIndex(s => s.id && s.id === a);
    if (i < 0) i = (parseInt(a) || 1) - 1;
    return [i, parseInt(b) || 0];
  };
  /* ---- presenter notes + timer (synced across windows) ---- */
  const chan = 'BroadcastChannel' in window ? new BroadcastChannel('alqai-deck:' + location.pathname) : null;
  if (chan) chan.onmessage = m => { if (m.data.ask) { chan.postMessage({ i: cur, k: shownCount(slides[cur]) }); return; } if (m.data.i !== cur) go(m.data.i, m.data.k, false); else { steps(slides[cur]).forEach((e, j) => { const was = e.classList.contains('shown'); j < m.data.k ? e.classList.add('shown') : hide(e); if (!was && j < m.data.k) play(e); }); stepUI(m.data.k); } };
  let t0 = null;
  function notes() {
    const s = slides[cur], n = slides[cur + 1];
    pres.querySelector('.nexttitle').textContent = 'Next: ' + (n ? (n.dataset.title || n.querySelector('h1,h2')?.textContent || '') : 'end');
    const st = steps(s), left = st.filter(e => !e.classList.contains('shown')).length;
    pres.querySelector('.nt').innerHTML = (st.length ? `<b>Steps left on this slide: ${left}</b><br><br>` : '') + (s.querySelector('.notes')?.innerHTML || '<i>No notes.</i>');
  }
  setInterval(() => { if (!t0) return; const t = Math.floor((Date.now() - t0) / 1000); pres.querySelector('.clock').textContent = String(Math.floor(t / 60)).padStart(2, '0') + ':' + String(t % 60).padStart(2, '0'); }, 1000);

  /* ---- keys, clicks, swipe ---- */
  addEventListener('keydown', e => {
    if (e.ctrlKey || e.metaKey || e.altKey) return;
    if (e.target.closest?.('button,input,select,textarea,a') && [' ', 'Enter', 'ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown'].includes(e.key)) return;
    const K = e.key;
    if (/^[0-9]$/.test(K)) { typed += K; return; }
    if (K === 'Enter' && typed) { go(+typed - 1); typed = ''; return; }
    typed = '';
    if (['ArrowRight', 'ArrowDown', ' ', 'PageDown'].includes(K)) { e.preventDefault(); next(); }
    else if (['ArrowLeft', 'ArrowUp', 'PageUp'].includes(K)) { e.preventDefault(); prev(); }
    else if (K === 'Home') go(0); else if (K === 'End') go(lastMain, -1);
    else if (K === 'o' || K === 'O' || K === 'Escape') { const b = document.body.classList; if (K === 'Escape') b.remove('overview'); else b.toggle('overview'); if (document.body.classList.contains('overview')) slides[cur].scrollIntoView({ block: 'center' }); fit(); }
    else if (K === 'p' || K === 'P') { document.body.classList.toggle('presenter'); t0 = t0 || Date.now(); fit(); }
    else if (K === 'f' || K === 'F') { document.fullscreenElement ? document.exitFullscreen() : document.documentElement.requestFullscreen?.(); }
    else if (K === 'b' || K === 'B' || K === '.') black.classList.toggle('on');
    else if (K === '?' || K === 'h' || K === 'H') help.classList.toggle('open');
    else if (K === 'a' || K === 'A') go(cur, -1);
    else if (K === 'r' || K === 'R') go(cur, 0);
    else if (K === 'm' || K === 'M') { document.body.classList.toggle('nomotion'); go(cur, shownCount(slides[cur])); }
  });
  slides.forEach((s, i) => s.addEventListener('click', e => { if (document.body.classList.contains('overview')) { e.stopPropagation(); document.body.classList.remove('overview'); fit(); go(i, i === cur ? shownCount(s) : 0); } }));
  let tx = null;
  addEventListener('touchstart', e => tx = e.touches[0].clientX, { passive: true });
  addEventListener('touchend', e => { if (tx === null) return; const d = e.changedTouches[0].clientX - tx; if (Math.abs(d) > 50) d < 0 ? next() : prev(); tx = null; });
  addEventListener('resize', fit);
  const onNav = () => { const [i, k] = fromHash(); if (i !== cur || k !== shownCount(slides[cur])) go(i, k, true, false); };
  addEventListener('hashchange', onNav); addEventListener('popstate', onNav);
  addEventListener('beforeprint', () => slides.forEach(s => s.querySelectorAll('svg').forEach(v => { v.pauseAnimations?.(); v.setCurrentTime?.(0); })));

  /* ---- start ---- */
  const start = () => { const fresh = !location.hash; measure(); fit(); const [i, k] = fromHash(); go(i, k, false, false); if (chan && fresh) chan.postMessage({ ask: 1 }); };
  document.fonts ? document.fonts.ready.then(start) : start();
  window.ALQDeck = { go, next, prev, slides, get current() { return [cur, shownCount(slides[cur])]; } };
})();
