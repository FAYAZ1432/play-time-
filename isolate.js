// اللعبة تستعمل خيوطًا متعددة، والمتصفح لا يسمح بها إلا بترويستين (COOP وCOEP) لا تضيفهما GitHub Pages.
// هذا الملف عامل خدمة يضيفهما: تُحمَّل الصفحة مرة، ثم تُعاد مرة واحدة تلقائيًا.
if (typeof window === 'undefined') {
  self.addEventListener('install', () => self.skipWaiting());
  self.addEventListener('activate', e => e.waitUntil(self.clients.claim()));
  self.addEventListener('fetch', e => {
    if (e.request.cache === 'only-if-cached' && e.request.mode !== 'same-origin') return;
    e.respondWith(fetch(e.request).then(r => {
      if (r.status === 0) return r;
      const h = new Headers(r.headers);
      h.set('Cross-Origin-Embedder-Policy', 'require-corp');
      h.set('Cross-Origin-Opener-Policy', 'same-origin');
      return new Response(r.body, {status: r.status, statusText: r.statusText, headers: h});
    }));
  });
} else if (window.crossOriginIsolated) {
  sessionStorage.removeItem('isolated');
} else if ('serviceWorker' in navigator && !sessionStorage.isolated) {
  window.isolating = true;
  navigator.serviceWorker.register(document.currentScript.src).then(() => navigator.serviceWorker.ready).then(() => {
    sessionStorage.isolated = 1;
    location.reload();
  }).catch(() => { window.isolating = false; load(); });
}
