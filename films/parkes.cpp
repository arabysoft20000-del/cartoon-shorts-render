// Parkes mystery signal: a 65 s vertical short with an Arabic voice-over.
// 22 shots. Every shot has its own clock, starting at 0.
#include "kit.h"
using namespace rk;

namespace {

// ------------------------------------------------------------------ small helpers
static Mat paint(const std::string& c, double rough = 0.9) { Surf s; s.rough = rough; return surf(c, s); }
static Mat pat(const std::string& c, Pat p, double w, double h, double ink = 0.5, const std::string& inkCol = "#1a1a1a") { Surf s; s.pattern = p; s.w = w; s.h = h; s.ink = ink; s.inkCol = inkCol; s.rough = 0.9; return surf(c, s); }
static Mat glow(const std::string& c, double emit = 2.0) { Surf s; s.rough = 0.6; s.emit = emit; return surf(c, s); }
static Mat glassM(const std::string& c) { Surf s; s.rough = 0.15; s.env = 0.4; return surf(c, s); }
static Mat addM(const std::string& c, double emit = 3.0) { Surf s; s.rough = .5; s.emit = emit; s.unlit = true; s.blend = Blend::Add; s.side = Side::Double; s.depthWrite = false; s.fog = false; return surf(c, s); }
static Mat alphaM(const std::string& c, double op) { Surf s; s.opacity = op; s.blend = Blend::Alpha; s.depthWrite = false; s.rough = .9; return surf(c, s); }
static double sat(double x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static double seg(double t, double a, double b) { return sat((t - a) / (b - a)); }
static double sio(double u) { return u * u * (3 - 2 * u); }

static N bx(vec3 size, vec3 c, Mat m, BoxOpt o = {}) { return box(size, c, m, o); }
static N cylN(double rTop, double rBot, double h, vec3 p, Mat m, int seg2 = 24, quat r = {}) { return mesh(cylinderGeo(rTop, rBot, h, seg2), m, p, r); }
static N ball(double r, vec3 p, Mat m) { return mesh(sphereGeo(r, 20, 14), m, p); }
static N barN(vec3 a, vec3 b, double t, Mat m) { return bar(a, b, t, m, true); }

static std::shared_ptr<Actor> cast(World& w, const std::string& who, vec3 at, double base = 0, bool seated = false) {
  auto a = w.keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = base, .seated = seated}));
  w.add(a->node);
  return a;
}

// ------------------------------------------------------------------ picture textures
static Tex texLockup() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#07141c"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(60,220,190,.18)"); c.lineWidth(2);
    for (int x = 0; x <= 512; x += 32) { c.beginPath(); c.moveTo(x, 0); c.lineTo(x, 320); c.stroke(); }
    for (int y = 0; y <= 320; y += 32) { c.beginPath(); c.moveTo(0, y); c.lineTo(512, y); c.stroke(); }
    c.strokeStyle("#4df0ad"); c.lineWidth(5); c.beginPath();
    for (int x = 0; x <= 512; x += 3) { double y = 180 + 20 * std::sin(x * .085) + 7 * std::sin(x * .31) + (x % 70 < 5 ? 22 : 0); if (x == 0) c.moveTo(x, y); else c.lineTo(x, y); }
    c.stroke();
    c.font("BarlowCondensed-ExtraBold", 36); c.fillStyle("#82f6c6"); c.textAlign("left"); c.fillText("LIVE FEED", 18, 46);
    c.fillStyle("rgba(77,240,173,.12)"); c.fillRect(0, 160, 512, 42);
  });
}
static Tex texRadar() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#06141a"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(90,220,200,.22)"); c.lineWidth(2);
    for (int i = 0; i < 6; i++) { c.beginPath(); c.arc(256, 168, 26 + i * 26, 0, 2 * PI); c.stroke(); }
    c.beginPath(); c.moveTo(256, 168); c.lineTo(470, 60); c.stroke();
    c.beginPath(); c.moveTo(256, 168); c.lineTo(420, 290); c.stroke();
    c.fillStyle("#ffd257"); c.beginPath(); c.arc(338, 118, 9, 0, 2 * PI); c.fill();
    c.font("BarlowCondensed-ExtraBold", 34); c.fillStyle("#8df1d2"); c.textAlign("left"); c.fillText("PARKES SITE", 16, 40);
    c.font("Anton-Regular", 30); c.fillStyle("#67d9ba"); c.fillText("SCAN", 16, 298);
  });
}
static Tex texYears() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#0d1424"); c.fillRect(0, 0, 512, 320);
    for (int i = 0; i < 17; i++) { double h = 40 + 150 * std::fabs(std::sin(i * 1.37 + .4)); c.fillStyle(i % 2 ? "#ffbd57" : "#f0714a"); c.fillRect(24 + i * 28, 286 - h, 20, h); }
    c.strokeStyle("rgba(255,255,255,.35)"); c.lineWidth(3); c.beginPath(); c.moveTo(16, 286); c.lineTo(500, 286); c.stroke();
    c.font("Anton-Regular", 62); c.fillStyle("#ffffff"); c.textAlign("left"); c.fillText("17 YEARS", 22, 70);
    c.font("BarlowCondensed-ExtraBold", 30); c.fillStyle("#ffcf7a"); c.fillText("NO SOURCE", 22, 106);
  });
}
static Tex texSpike() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#07141c"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(60,220,190,.18)"); c.lineWidth(2);
    for (int x = 0; x <= 512; x += 32) { c.beginPath(); c.moveTo(x, 0); c.lineTo(x, 320); c.stroke(); }
    for (int y = 0; y <= 320; y += 32) { c.beginPath(); c.moveTo(0, y); c.lineTo(512, y); c.stroke(); }
    c.strokeStyle("#5cf7b9"); c.lineWidth(5); c.beginPath();
    for (int x = 0; x <= 512; x += 3) { double y = 190 + 8 * std::sin(x * .13); if (x > 230 && x < 282) y = 190 - 130 * std::sin((x - 230) / 52.0 * PI); c.lineTo(x, y); }
    c.stroke();
    c.font("Anton-Regular", 48); c.fillStyle("#ffdf6e"); c.textAlign("left"); c.fillText("SIGNAL!", 18, 58);
  });
}
static Tex texNoMatch() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#1d0c12"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(255,120,110,.2)"); c.lineWidth(2);
    for (int y = 0; y <= 320; y += 32) { c.beginPath(); c.moveTo(0, y); c.lineTo(512, y); c.stroke(); }
    c.strokeStyle("#ff8a6e"); c.lineWidth(5); c.beginPath();
    for (int x = 0; x <= 512; x += 3) { double y = 190 + 10 * std::sin(x * .21) + 5 * std::sin(x * .7); c.lineTo(x, y); }
    c.stroke();
    c.font("Anton-Regular", 72); c.fillStyle("#ffefea"); c.textAlign("center"); c.fillText("NO MATCH", 256, 96);
    c.font("BarlowCondensed-ExtraBold", 38); c.fillStyle("#ffb199"); c.fillText("NOT LIGHTNING", 256, 282);
  });
}
static Tex texLocal() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#07141c"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(90,220,200,.22)"); c.lineWidth(2);
    for (int i = 0; i < 7; i++) { c.beginPath(); c.arc(256, 170, 22 + i * 22, 0, 2 * PI); c.stroke(); }
    c.fillStyle("#ffdf6e"); c.beginPath(); c.arc(322, 214, 12, 0, 2 * PI); c.fill();
    c.font("Anton-Regular", 66); c.fillStyle("#ffffff"); c.textAlign("center"); c.fillText("LOCAL?", 256, 78);
    c.font("BarlowCondensed-ExtraBold", 34); c.fillStyle("#ffd66e"); c.fillText("NOT FROM SPACE", 256, 300);
  });
}
static Tex texMatch() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#06121a"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("#49f0c0"); c.lineWidth(5); c.beginPath();
    for (int x = 0; x <= 250; x += 3) { double y = 92 + 17 * std::sin(x * .12) + 5 * std::sin(x * .45); if (x == 0) c.moveTo(x, y); else c.lineTo(x, y); }
    c.stroke();
    c.font("Anton-Regular", 44); c.fillStyle("#8ff5d4"); c.textAlign("left"); c.fillText("2450 MHz", 18, 54);
    c.font("Anton-Regular", 64); c.fillStyle("#ffdf6e"); c.textAlign("center"); c.fillText("=", 256, 120);
    c.strokeStyle("#ffb95a"); c.lineWidth(7); c.strokeRect(320, 40, 156, 104);
    c.fillStyle("#ffb95a"); c.fillRect(340, 58, 80, 56); c.fillStyle("#1a1208"); c.fillRect(430, 62, 30, 60);
    c.strokeStyle("#ffb95a"); c.lineWidth(4); c.beginPath(); c.arc(358, 116, 16, 0, PI); c.stroke();
    c.font("BarlowCondensed-ExtraBold", 40); c.fillStyle("#ffbd6b"); c.textAlign("center"); c.fillText("MICROWAVE", 256, 214);
    c.font("Anton-Regular", 50); c.fillStyle("#ffffff"); c.fillText("CASE CLOSED?", 256, 280);
  });
}
static Tex texFreq() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#06121a"); c.fillRect(0, 0, 512, 320);
    c.strokeStyle("rgba(80,235,200,.2)"); c.lineWidth(2);
    for (int x = 0; x <= 512; x += 32) { c.beginPath(); c.moveTo(x, 0); c.lineTo(x, 320); c.stroke(); }
    for (int y = 0; y <= 320; y += 32) { c.beginPath(); c.moveTo(0, y); c.lineTo(512, y); c.stroke(); }
    c.strokeStyle("#4df0ad"); c.lineWidth(5); c.beginPath();
    for (int x = 0; x <= 512; x += 2) { double y = 140 + 34 * std::sin(x * .55) * std::exp(-0.5 * std::pow((x - 256) / 140.0, 2)); if (x == 0) c.moveTo(x, y); else c.lineTo(x, y); }
    c.stroke();
    c.font("Anton-Regular", 88); c.fillStyle("#ffffff"); c.textAlign("center"); c.fillText("2450 MHz", 256, 72);
    c.font("Anton-Regular", 58); c.fillStyle("#ffdf6e"); c.fillText("MICROWAVE?", 256, 282);
    c.font("BarlowCondensed-ExtraBold", 36); c.fillStyle("#8ff5d4"); c.fillText("MICROWAVE BAND", 256, 306);
  });
}
static Tex texWhiteboard() {
  return tex(640, 420, [](Canvas& c) {
    c.fillStyle("#f4f1e6"); c.fillRect(0, 0, 640, 420);
    c.strokeStyle("#9aa0a6"); c.lineWidth(8); c.strokeRect(10, 10, 620, 400);
    c.font("BarlowCondensed-ExtraBold", 40); c.fillStyle("#243b4a"); c.fillText("SIGNAL: 0.3 s, 17 yrs", 34, 160);
    c.fillText("NOT LIGHTNING", 250, 340);
    c.font("Anton-Regular", 120); c.fillStyle("#e0a91d"); c.fillText("?", 530, 380);
    c.font("Arimo-Bold", 28); c.fillStyle("#445c6e"); c.fillText("PARKES  ·  NSW  ·  AUSTRALIA", 34, 390);
  });
}
static Tex texParkesSign() {
  return tex(768, 160, [](Canvas& c) {
    c.fillStyle("#12212a"); c.fillRect(0, 0, 768, 160);
    c.strokeStyle("#ffcd6e"); c.lineWidth(6); c.strokeRect(8, 8, 752, 144);
    c.font("Anton-Regular", 86); c.fillStyle("#ffe2a8"); c.textAlign("center"); c.fillText("PARKES", 384, 108);
    c.font("BarlowCondensed-ExtraBold", 28); c.fillStyle("#ffcd6e"); c.fillText("OBSERVATORY  ·  AUSTRALIA", 384, 144);
  });
}
static Tex texRack2() {
  return tex(256, 512, [](Canvas& c) {
    c.fillStyle("#161d26"); c.fillRect(0, 0, 256, 512);
    for (int r = 0; r < 9; r++) {
      double y = 10 + r * 55; c.fillStyle("#0a0f15"); c.fillRect(10, y, 236, 46); c.strokeStyle("#2a3844"); c.lineWidth(2); c.strokeRect(10, y, 236, 46);
      for (int i = 0; i < 7; i++) { c.fillStyle(i == r % 7 ? "#6cff9f" : (i % 3 == 0 ? "#ffb347" : "#3a5a66")); c.beginPath(); c.arc(34 + i * 24, y + 14, 4.5, 0, 2 * PI); c.fill(); }
      c.fillStyle("#24323c"); c.fillRect(28, y + 27, 120, 9);
      if (r % 2 == 0) { c.fillStyle("#9fe9ff"); c.fillRect(172, y + 10, 36, 26); }
      else { c.fillStyle("#28333c"); c.beginPath(); c.arc(190, y + 23, 14, 0, 2 * PI); c.fill(); c.strokeStyle("#7d8e9c"); c.lineWidth(3); c.stroke(); }
    }
  });
}
static Tex texKeypad() {
  return tex(180, 320, [](Canvas& c) {
    c.fillStyle("#20242b"); c.fillRect(0, 0, 180, 320);
    c.fillStyle("#0b1a12"); c.fillRect(18, 14, 144, 58);
    const char* labels[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "STOP", "GO"};
    for (int i = 0; i < 12; i++) {
      int col = i % 3, row = i / 3; double x = 16 + col * 52, y = 92 + row * 54;
      c.fillStyle(i == 11 ? "#3c8f5e" : i == 10 ? "#9c3b33" : "#39414c");
      c.beginPath(); c.roundRect(x, y, 44, 42, 8); c.fill();
      c.font("Arimo-Bold", 20); c.fillStyle("#e9eef2"); c.textAlign("center"); c.fillText(labels[i], x + 22, y + 28);
    }
  });
}
static Tex texTimer(const char* s) {
  return tex(256, 110, [s](Canvas& c) {
    c.fillStyle("#04120b"); c.fillRect(0, 0, 256, 110);
    c.font("ArchivoBlack-Regular", 76); c.fillStyle("#7dffb0"); c.textAlign("center"); c.fillText(s, 128, 84);
  });
}
static Tex texMugLabel() {
  return tex(256, 110, [](Canvas& c) {
    c.fillStyle("#0b1b22"); c.fillRect(0, 0, 256, 110);
    c.font("Anton-Regular", 64); c.fillStyle("#ffdc86"); c.textAlign("center"); c.fillText("STAFF", 128, 84);
  });
}
static Tex texClock2() {
  return tex(256, 256, [](Canvas& c) {
    c.fillStyle("#f5f0e4"); c.beginPath(); c.arc(128, 128, 112, 0, 2 * PI); c.fill();
    c.strokeStyle("#26303c"); c.lineWidth(12); c.stroke();
    for (int i = 0; i < 12; i++) { double a = i * PI / 6; c.lineWidth(i % 3 == 0 ? 7 : 4); c.beginPath(); c.moveTo(128 + std::cos(a) * 92, 128 + std::sin(a) * 92); c.lineTo(128 + std::cos(a) * 106, 128 + std::sin(a) * 106); c.stroke(); }
    c.lineWidth(9); c.beginPath(); c.moveTo(128, 128); c.lineTo(128 + 54, 128 - 24); c.stroke();
    c.lineWidth(6); c.beginPath(); c.moveTo(128, 128); c.lineTo(128 - 16, 128 - 82); c.stroke();
    c.fillStyle("#d2452f"); c.beginPath(); c.arc(128, 128, 10, 0, 2 * PI); c.fill();
  });
}
static Tex texWindowNight() {
  return tex(640, 480, [](Canvas& c) {
    auto g = c.createLinearGradient(0, 0, 0, 480); g.addColorStop(0, "#07173f"); g.addColorStop(0.6, "#122a63"); g.addColorStop(1, "#3a3c6a");
    c.fillStyle(g); c.fillRect(0, 0, 640, 480);
    for (int i = 0; i < 90; i++) { double x = (i * 137.5 + 31) - std::floor((i * 137.5 + 31) / 640) * 640, y = (i * 73.3 + 17) - std::floor((i * 73.3 + 17) / 330) * 330; double r = 1.2 + (i % 4) * 0.7; c.fillStyle(i % 5 == 0 ? "#ffe6a8" : "#dfe9ff"); c.beginPath(); c.arc(x, y, r, 0, 2 * PI); c.fill(); }
    c.fillStyle("#fff2c4"); c.beginPath(); c.arc(500, 96, 46, 0, 2 * PI); c.fill();
    c.fillStyle("#0b1f4e"); c.beginPath(); c.arc(484, 82, 40, 0, 2 * PI); c.fill();
    c.fillStyle("#141a2e"); c.beginPath(); c.moveTo(0, 480); c.lineTo(0, 400); c.lineTo(180, 370); c.lineTo(360, 408); c.lineTo(640, 380); c.lineTo(640, 480); c.fill();
    c.strokeStyle("#1b2337"); c.lineWidth(8); c.beginPath(); c.moveTo(470, 480); c.lineTo(470, 360); c.stroke();
    c.fillStyle("#2a3147"); c.beginPath(); c.ellipse(470, 350, 54, 26, -0.45, 0, 2 * PI); c.fill();
  });
}
static Tex texSiteWindow() {
  return tex(640, 420, [](Canvas& c) {
    c.fillStyle("#1a0f14"); c.fillRect(0, 0, 640, 420);
    auto g = c.createLinearGradient(0, 0, 0, 420); g.addColorStop(0, "#ffd98a"); g.addColorStop(1, "#f0a04c");
    c.fillStyle(g); c.fillRect(18, 18, 604, 384);
    c.fillStyle("#e9b066"); c.fillRect(18, 300, 604, 102);
    c.fillStyle("#b9b3a2"); c.fillRect(18, 280, 604, 26);
    // microwave in the window
    c.fillStyle("#2c2f36"); c.fillRect(380, 150, 150, 96);
    c.fillStyle("#15181d"); c.fillRect(392, 160, 96, 74);
    c.fillStyle("#ffe5a0"); c.beginPath(); c.arc(412, 196, 16, 0, 2 * PI); c.fill();
    c.fillStyle("#3c8f5e"); c.fillRect(500, 162, 22, 14);
    // silhouette of a hungry man holding a plate
    c.fillStyle("#3a1d22");
    c.beginPath(); c.arc(250, 170, 48, 0, 2 * PI); c.fill();
    c.beginPath(); c.roundRect(196, 214, 108, 110, 26); c.fill();
    c.fillStyle("#4a262b"); c.beginPath(); c.ellipse(340, 250, 54, 16, 0, 0, 2 * PI); c.fill();
    c.fillStyle("#f6e7c7"); c.beginPath(); c.ellipse(340, 236, 34, 14, 0, 0, 2 * PI); c.fill();
    c.fillStyle("#6b3b2a"); c.beginPath(); c.arc(340, 228, 14, 0, 2 * PI); c.fill();
    c.fillStyle("#f0a04c"); c.beginPath(); c.arc(360, 204, 12, 0, 2 * PI); c.fill(); c.beginPath(); c.arc(376, 180, 9, 0, 2 * PI); c.fill();
  });
}
static Tex texProductPoster() {
  return tex(512, 640, [](Canvas& c) {
    c.fillStyle("#ffd45e"); c.fillRect(0, 0, 512, 640);
    c.fillStyle("#d94a2f"); c.fillRect(0, 0, 512, 120);
    c.font("Anton-Regular", 78); c.fillStyle("#fff7df"); c.textAlign("center"); c.fillText("GALAXY", 256, 88);
    c.fillStyle("#20304a"); c.beginPath(); c.arc(256, 300, 130, 0, 2 * PI); c.fill();
    c.strokeStyle("#ffd45e"); c.lineWidth(10); c.beginPath(); c.ellipse(256, 300, 190, 62, -0.3, 0, 2 * PI); c.stroke();
    c.font("BarlowCondensed-ExtraBold", 62); c.fillStyle("#20304a"); c.fillText("LISTEN TO THE SKY", 256, 520);
    c.font("BarlowCondensed-ExtraBold", 34); c.fillStyle("#7a2c1c"); c.fillText("PARKES RADIO TELESCOPE", 256, 574);
  });
}
static Tex texFormulae() {
  return tex(512, 320, [](Canvas& c) {
    c.fillStyle("#0c121e"); c.fillRect(0, 0, 512, 320);
    c.font("Arimo-Bold", 34); c.fillStyle("#8fd7ff"); c.textAlign("left");
    c.fillText("P = 0?  SNR = 0?", 26, 62);
    c.fillStyle("#ffd77a"); c.fillText("t = 17 years", 26, 118);
    c.fillStyle("#9df0c0"); c.fillText("f = 2450 MHz", 26, 174);
    c.fillStyle("#ff9d8a"); c.fillText("source = ???", 26, 230);
    c.strokeStyle("#2a4a66"); for (int i = 0; i < 6; i++) { c.beginPath(); c.moveTo(26, 258 + i * 10); c.lineTo(280 + i * 25, 258 + i * 10); c.stroke(); }
  });
}

// ------------------------------------------------------------------ signal wave rings
static void addWave(World& w, vec3 a, vec3 b, double t0, double t1, int n, double r0, double r1, double arc, const std::string& col, double lift = 0.0) {
  Mat m = addM(col, 2.6);
  Geo ring = torusGeo(1.0, 0.06, 8, 44);
  struct R { N n; int i; };
  std::vector<R> rs;
  for (int i = 0; i < n; i++) { N nd = mesh(ring, m, {0, 0, 0}); nd->visible = false; nd->cast = false; nd->receive = false; w.add(nd); rs.push_back({nd, i}); }
  w.tick([rs, a, b, t0, t1, n, r0, r1, arc, lift](double t, World&) {
    for (auto& e : rs) {
      double i = e.i;
      double ti0 = t0 + (t1 - t0) * 0.42 * (n > 1 ? i / (n - 1) : 0);
      double ti1 = ti0 + (t1 - t0) * 0.58;
      double u = (t - ti0) / (ti1 - ti0);
      if (u < 0 || u > 1) { e.n->visible = false; continue; }
      e.n->visible = true;
      vec3 p = a + (b - a) * u;
      p.y += arc * std::sin(PI * u) + lift;
      double s = r0 + (r1 - r0) * u;
      e.n->pos = p; e.n->scl = {s, s, s};
      e.n->rot = euler(0.35 * std::sin(u * 5.0 + i), 0.2 * std::sin(u * 4 + i * 1.7), 0);
    }
  });
}

// ------------------------------------------------------------------ OUTBACK + TELESCOPE
struct Out { std::shared_ptr<World> w; N dishAz; N dishEl; N dishRoot; };

static N makeTelescope(N& azOut, N& elOut) {
  Mat concrete = paint("#9a9aa2", .9);
  Mat steel = paint("#5a6270", .55);
  Mat white = surf("#e9edf4", [] { Surf s; s.rough = .5; s.metal = .15; s.pattern = Pat::Block; s.w = 1.3; s.h = 1.3; s.ink = .18; s.inkCol = "#b7c0d2"; return s; }());
  N root = group();
  root->add(cylN(3.6, 4.0, 0.5, {0, 0.25, 0}, concrete, 28));
  root->add(cylN(2.6, 3.3, 1.7, {0, 1.35, 0}, concrete, 28));
  root->add(cylN(1.5, 2.2, 2.6, {0, 3.5, 0}, steel, 28));
  root->add(cylN(2.6, 2.6, 0.22, {0, 2.25, 0}, paint("#d0a63e", .8), 28));
  // diagonal struts
  for (int i = 0; i < 8; i++) { double a = i * PI / 4 + .2; vec3 p0{std::cos(a) * 3.3, 0.5, std::sin(a) * 3.3}, p1{std::cos(a) * 1.1, 4.4, std::sin(a) * 1.1}; root->add(barN(p0, p1, 0.14, steel)); }
  // azimuth turntable
  N az = group(); az->pos = {0, 4.85, 0}; root->add(az);
  az->add(cylN(2.2, 2.2, 0.42, {0, 0, 0}, paint("#3d4554", .6), 28));
  N el = group(); el->pos = {0, 1.1, 0}; el->rot = euler(0.62, 0, 0); az->add(el);
  el->add(cylN(1.5, 1.2, 1.1, {0, -0.55, 0}, steel, 24));
  // dish: concave lathe, apex at local y=0, rim at y=3.3, radius 7.5
  std::vector<vec2> prof; for (int i = 0; i <= 12; i++) { double r = 7.5 * i / 12.0; prof.push_back({r, 3.3 * std::pow(r / 7.5, 1.8)}); }
  { Surf s; s.rough = .5; s.metal = .15; s.pattern = Pat::Block; s.w = 1.35; s.h = 1.35; s.ink = .16; s.inkCol = "#aeb8ca"; s.side = Side::Double; N dish = mesh(latheGeo(prof, 48), surf("#e9edf4", s), {}); el->add(dish); }
  // rim
  { N rim = mesh(torusGeo(7.5, 0.18, 10, 64), paint("#cdd5e2", .5), {0, 3.3, 0}, euler(PI / 2, 0, 0)); el->add(rim); }
  { N rim2 = mesh(torusGeo(5.2, 0.10, 8, 56), steel, {0, 1.62, 0}, euler(PI / 2, 0, 0)); el->add(rim2); }
  // ribs on the back
  for (int i = 0; i < 12; i++) { double a = i * PI / 6; el->add(barN({std::cos(a) * 1.4, -0.9, std::sin(a) * 1.4}, {std::cos(a) * 7.45, 3.15, std::sin(a) * 7.45}, 0.12, steel)); }
  // feed struts + cabin
  for (int i = 0; i < 4; i++) { double a = i * PI / 2 + PI / 4; el->add(barN({std::cos(a) * 7.3, 3.15, std::sin(a) * 7.3}, {0, 7.1, 0}, 0.16, steel)); }
  el->add(bx({1.5, 1.6, 1.5}, {0, 7.1, 0}, paint("#e4e8ef", .6), {.r = .18}));
  el->add(bx({1.7, 0.22, 1.7}, {0, 7.95, 0}, paint("#d94a35", .6), {.r = .08}));
  el->add(cylN(0.42, 0.5, 0.35, {0, 6.1, 0}, paint("#2a303c", .5), 20));
  // red beacon on top
  el->add(ball(0.22, {0, 8.25, 0}, glow("#ff4a3a", 2.6)));
  // little ladders and a platform rail
  el->add(mesh(torusGeo(2.35, 0.07, 6, 40), paint("#f2c14e", .6), {0, 0.15, 0}, euler(PI / 2, 0, 0)));
  for (int i = 0; i < 10; i++) { double a = i * PI / 5; el->add(barN({std::cos(a) * 2.35, 0.15, std::sin(a) * 2.35}, {std::cos(a) * 2.35, 1.15, std::sin(a) * 2.35}, 0.05, paint("#f2c14e", .6))); }
  el->add(mesh(torusGeo(2.35, 0.06, 6, 40), paint("#f2c14e", .6), {0, 1.15, 0}, euler(PI / 2, 0, 0)));
  azOut = az; elOut = el;
  return root;
}

static Out outback(vec3 dishPos = {0, 0, 0}, bool building = false, vec3 bPos = {12, 0, -3}, bool siteWindow = true) {
  Out o; auto w = o.w = std::make_shared<World>("night");
  w->look.stars = 1; w->look.moon = 1; w->look.fogNear = 60; w->look.fogFar = 320;
  w->look.sat = 1.08;
  breathe(*w, {.place = "desert", .time = "night", .weather = "clear"});
  Mat dirt = pat("#7a5a3f", Pat::Dirt, 3.0, 2.2, .35, "#3b2a1e");
  N set = group();
  set->add(bx({400, 0.2, 400}, {0, -0.1, 0}, dirt));
  // house-like patches of sand
  { N n = mesh(sphereGeo(1, 24, 10), pat("#8a6746", Pat::Dirt, 2.4, 1.8, .25, "#3b2a1e"), {10, -0.25, 22}); n->scl = {22, 0.5, 9}; set->add(n); }
  { N n = mesh(sphereGeo(1, 24, 10), pat("#7c5c40", Pat::Dirt, 2.4, 1.8, .25, "#3b2a1e"), {-24, -0.25, 8}); n->scl = {18, 0.45, 8}; set->add(n); }
  // distant hills + close dunes
  Mat hill = paint("#343d5e", .95), dune = paint("#4c4156", .95);
  for (auto [x, z, sx, sy] : std::vector<std::array<double, 4>>{{-70, -150, 55, 13}, {10, -170, 70, 16}, {95, -140, 50, 11}, {-120, -90, 45, 8}, {120, -80, 45, 9}})
    { N n = ball(1, {x, -2, z}, hill); n->scl = {sx, sy, 20}; set->add(n); }
  for (auto [x, z, sx, sy, sz] : std::vector<std::array<double, 5>>{{-28, -30, 16, 2.2, 8}, {26, -34, 18, 2.6, 9}, {44, 2, 12, 1.7, 7}, {-40, 12, 14, 1.9, 8}})
    { N n = ball(1, {x, -0.7, z}, dune); n->scl = {sx, sy, sz}; set->add(n); }
  // rocks + spinifex tufts
  std::vector<Put> rocks, tufts;
  for (int i = 0; i < 26; i++) { double x = -26 + (i * 37 % 52), z = -18 + (i * 53 % 44); double s = 0.25 + (i % 5) * 0.16; rocks.push_back({{x, 0.05, z}, s, (double)(i * 37 % 90), 0}); }
  for (int i = 0; i < 40; i++) { double x = -30 + (i * 29 % 60), z = -20 + (i * 41 % 50); double s = 0.35 + (i % 4) * 0.14; tufts.push_back({{x, 0.16, z}, s, (double)(i * 61 % 90), 0}); }
  set->add(many(sphereGeo(1, 10, 6), pat("#6b5446", Pat::Rock, .5, .5, .2, "#33261e"), rocks));
  set->add(many(sphereGeo(0.6, 8, 6), paint("#3f4a2e", .95), tufts));
  // posts of the access track
  for (int i = 0; i < 8; i++) { double z = 6 + i * 4.5; set->add(bx({0.12, 1.1, 0.12}, {9.5 + i * .4, 0.55, z}, paint("#d8d2c2", .9))); }
  // telescope
  N root = makeTelescope(o.dishAz, o.dishEl); root->pos = dishPos; o.dishRoot = root; set->add(root);
  // small sign on the pedestal
  set->add(decal(texParkesSign(), 3.0, 0.62, {dishPos.x, 2.0, dishPos.z + 3.55}, DecalOpt{.emit = 0.25}));
  // site building
  if (building) {
    double x = bPos.x, z = bPos.z;
    Mat wallM = paint("#d9cfb8", .95), roofM = paint("#454b5a", .8), trim = paint("#f0ead8", .85);
    set->add(bx({5.8, 2.7, 3.8}, {x, 1.35, z}, wallM));
    set->add(bx({6.2, 0.26, 4.2}, {x, 2.83, z}, roofM, {.r = .06}));
    set->add(bx({6.34, 0.18, 4.34}, {x, 2.62, z}, trim));
    set->add(bx({6.0, 0.35, 4.0}, {x, 0.18, z}, paint("#8b8478", .9)));
    // door
    set->add(bx({0.95, 2.05, 0.08}, {x - 1.6, 1.035, z + 1.93}, paint("#54697a", .7), {.r = .04}));
    set->add(ball(0.06, {x - 1.28, 1.02, z + 1.98}, paint("#f0c14b", .3)));
    // windows on the front
    for (int i = 0; i < 2; i++) {
      double wx = x + (i ? 1.55 : 0.3), wy = 1.62, wz = z + 1.92;
      set->add(bx({1.25, 1.0, 0.1}, {wx, wy, wz}, trim, {.r = .03}));
      if (i == 1 && siteWindow) { set->add(decal(texSiteWindow(), 1.08, 0.84, {wx, wy, wz + 0.06}, DecalOpt{.emit = 1.35})); }
      else { set->add(decal(texWindowNight(), 1.08, 0.84, {wx, wy, wz + 0.06}, DecalOpt{.emit = 0.25})); }
      set->add(bx({0.06, 0.94, 0.08}, {wx, wy, wz + 0.08}, trim));
      set->add(bx({1.14, 0.05, 0.08}, {wx, wy, wz + 0.08}, trim));
    }
    // lamp above the door + porch
    set->add(bx({0.22, 0.14, 0.16}, {x - 1.6, 2.35, z + 2.0}, glow("#ffd98a", 3.0)));
    set->add(bx({1.5, 0.12, 0.8}, {x - 1.6, 2.3, z + 2.3}, roofM));
    w->lamps.push_back({{x - 1.6, 2.25, z + 2.2}, hex("#ffca7a"), 2.2, 9});
    w->lamps.push_back({{x + 1.55, 1.7, z + 2.6}, hex("#ffbe66"), 1.4, 7});
    // water tank on the roof
    set->add(cylN(0.55, 0.55, 1.2, {x + 2.0, 3.5, z - 0.8}, paint("#b8bcc4", .6), 20));
  }
  w->add(bake(set));
  w->nearShadow = {{dishPos.x, 2, dishPos.z}, 26}; w->farShadow.at = {dishPos.x, 0, dishPos.z};
  // soft warm wash at the base for colour
  w->lamps.push_back({{dishPos.x + 5, 1.2, dishPos.z + 7}, hex("#ffb46a"), 0.30, 14});
  o.w = w; return o;
}

// ------------------------------------------------------------------ CONTROL ROOM
struct Ctrl {
  std::shared_ptr<World> w;
  N spike, noMatch, local, match, freq, years;
};

static Ctrl controlRoom() {
  Ctrl c; auto w = c.w = std::make_shared<World>("roomNight");
  breathe(*w, {.place = "room", .strength = 0.55});
  Mat floor = pat("#5a4a44", Pat::Planks, 1.9, .16, .45, "#241c1a");
  Mat wallM = pat("#3e6068", Pat::Siding, 1.6, .5, .25, "#233a41");
  Mat trim = paint("#e9e3d2", .85);
  Mat dark = paint("#222a34", .75);
  Mat wood = pat("#6d5540", Pat::Planks, 1.6, .2, .4, "#33251a");
  N set = group();
  set->add(bx({7.4, 0.2, 8.2}, {0, -0.1, 0.9}, floor));
  set->add(bx({7.4, 0.18, 0.06}, {0, 0.09, -2.66}, trim));
  // back wall (with no holes) and side walls, ceiling
  set->add(wall(-3.7, 3.7, 0, 3.15, -2.68, {}, 0.14, wallM));
  set->add(wall(-3.7, 3.7, 0, 3.15, 5.0, {}, 0.14, wallM));
  set->add(bx({0.14, 3.15, 7.8}, {-3.75, 1.575, 1.1}, wallM)); set->add(bx({0.14, 3.15, 7.8}, {3.75, 1.575, 1.1}, wallM));
  set->add(bx({7.6, 0.12, 8.0}, {0, 3.2, 1.0}, paint("#1d2830", .9)));
  for (double cx : {-1.5, 1.5}) { set->add(bx({1.5, 0.05, 0.6}, {cx, 3.1, 0.7}, glow("#fff0cf", 1.25))); set->add(bx({1.62, 0.07, 0.72}, {cx, 3.13, 0.7}, paint("#5b636a", .6))); }
  for (double cx : {-2.1, -0.7, 0.7, 2.1}) set->add(bx({0.14, 0.16, 7.8}, {cx, 3.1, 1.1}, paint("#2c363c", .8)));
  // datum stripe
  set->add(bx({7.36, 0.08, 0.03}, {0, 1.28, -2.6}, paint("#d9a441", .8)));
  // wall monitors
  Tex screens[3] = {texLockup(), texRadar(), texSpike()};
  for (int i = 0; i < 3; i++) {
    double x = -1.08 + i * 1.08;
    set->add(bx({0.96, 0.66, 0.07}, {x, 2.06, -2.6}, dark, {.r = .04}));
    set->add(decal(screens[i], 0.86, 0.54, {x, 2.06, -2.555}, DecalOpt{.emit = 1.25}));
    set->add(bx({0.5, 0.06, 0.05}, {x, 2.42, -2.62}, dark));
  }
  set->add(decal(texParkesSign(), 2.7, 0.56, {0, 2.66, -2.6}, DecalOpt{.emit = 0.35}));
  // overlays (hidden until a shot shows them)
  auto mkOv = [&](Tex t, double ww, double hh, vec3 p) { N n = decal(t, ww, hh, p, DecalOpt{.emit = 1.35, .offset = -4}); n->visible = false; set->add(n); return n; };
  c.spike = mkOv(texSpike(), 0.86, 0.54, {0, 2.06, -2.545});
  c.noMatch = mkOv(texNoMatch(), 0.86, 0.54, {0, 2.06, -2.545});
  c.local = mkOv(texLocal(), 0.86, 0.54, {0, 2.06, -2.545});
  c.match = mkOv(texMatch(), 0.86, 0.54, {0, 2.06, -2.545});
  c.freq = mkOv(texFreq(), 0.86, 0.54, {0, 2.06, -2.545});
  c.years = mkOv(texYears(), 0.86, 0.54, {0, 2.06, -2.545});
  // whiteboard on the back wall left
  set->add(bx({1.62, 1.1, 0.05}, {-2.62, 2.02, -2.59}, paint("#c9c4b4", .6), {.r = .02}));
  set->add(decal(texWhiteboard(), 1.52, 1.0, {-2.62, 2.02, -2.555}, DecalOpt{.emit = 0.35}));
  set->add(bx({1.72, 0.05, 0.12}, {-2.62, 1.44, -2.54}, paint("#b8b2a2", .5)));
  // server rack right
  set->add(bx({0.95, 2.25, 0.62}, {2.95, 1.125, -2.3}, paint("#161c24", .7), {.r = .03}));
  set->add(decal(texRack2(), 0.84, 1.98, {2.95, 1.17, -1.985}, DecalOpt{.emit = 1.0}));
  set->add(ball(0.05, {2.95, 2.42, -1.98}, glow("#61ff9b", 3)));
  // a small filing cabinet left with plant
  set->add(bx({0.95, 1.05, 0.55}, {-2.9, 0.525, -1.9}, paint("#65717a", .7), {.r = .03}));
  for (int i = 0; i < 3; i++) { set->add(bx({0.82, 0.26, 0.04}, {-2.9, 0.22 + i * 0.32, -1.61}, paint("#7c8892", .6), {.r = .02})); set->add(bx({0.22, 0.035, 0.04}, {-2.9, 0.26 + i * 0.32, -1.58}, paint("#c9d1d8", .4))); }
  // product poster left of monitors
  set->add(bx({0.72, 0.92, 0.04}, {-1.62, 2.02, -2.6}, paint("#2a2018", .8)));
  set->add(decal(texProductPoster(), 0.64, 0.84, {-1.62, 2.02, -2.565}, DecalOpt{.emit = 0.15}));
  // desk under monitors
  set->add(bx({3.9, 0.08, 0.9}, {0.35, 0.8, -2.05}, wood, {.r = .02}));
  set->add(bx({3.8, 0.62, 0.06}, {0.35, 0.42, -2.47}, paint("#4c3d30", .85)));
  for (double x : {-1.5, 2.2}) for (double z : {-2.35, -1.72}) set->add(bx({0.1, 0.78, 0.1}, {x, 0.39, z}, paint("#2e2620", .7)));
  // desk clutter: keyboards, mug, binders, papers, lamp, mic
  set->add(bx({0.58, 0.035, 0.19}, {-0.35, 0.86, -1.8}, paint("#191d23", .6), {.r = .015}));
  set->add(bx({0.58, 0.035, 0.19}, {0.85, 0.86, -1.8}, paint("#191d23", .6), {.r = .015}));
  set->add(cylN(0.06, 0.048, 0.13, {1.75, 0.9, -1.82}, paint("#e6e0d0", .5), 20));
  set->add(mesh(torusGeo(0.045, 0.012, 6, 16), paint("#e6e0d0", .5), {1.82, 0.9, -1.82}, euler(PI / 2, 0, 0)));
  Mat binderCols[4] = {paint("#a9452f", .8), paint("#2f6f8a", .8), paint("#d2a13c", .8), paint("#3f7d54", .8)};
  for (int i = 0; i < 6; i++) { double x = 1.5 + (i % 3) * 0.11; set->add(bx({0.09, 0.32 + (i % 2) * 0.04, 0.24}, {x, 1.0 + (i % 2) * 0.02, -2.28}, binderCols[i % 4])); }
  // paper stacks
  Mat paper = paint("#f2eddc", .9);
  for (int i = 0; i < 5; i++) { set->add(bx({0.3, 0.012, 0.21}, {1.9 + (i % 2) * .035, 0.85 + i * .014, -2.02 + (i % 3) * .03}, paper, {.r = .003, .rot = vec3{0, (i * 0.22) - .2, 0}})); }
  for (int i = 0; i < 4; i++) { set->add(bx({0.28, 0.01, 0.2}, {-2.0 + (i % 2) * .04, 0.85 + i * .012, -1.68}, paper, {.rot = vec3{0, 0.15 * i, 0}})); }
  // desk lamp
  set->add(cylN(0.16, 0.18, 0.04, {-1.95, 0.85, -2.2}, paint("#2b3038", .5), 20));
  set->add(barN({-1.95, 0.86, -2.2}, {-1.82, 1.32, -2.12}, 0.028, paint("#333a44", .4)));
  set->add(barN({-1.82, 1.32, -2.12}, {-1.58, 1.46, -2.02}, 0.028, paint("#333a44", .4)));
  set->add(mesh(coneGeo(0.25, 0.3, 24, true), surf("#e8b86a", {.rough = .5, .emit = 0.55, .side = Side::Double}), {-1.5, 1.42, -2.0}, euler(0.4, 0, 0.55)));
  set->add(ball(0.09, {-1.44, 1.32, -1.95}, glow("#fff0c8", 3.0)));
  // floor paper stacks + waste bin for the 17-year mess
  for (int s = 0; s < 3; s++) for (int i = 0; i < 4 + s; i++) set->add(bx({0.3, 0.02, 0.22}, {2.25 - s * 0.15, 0.02 + i * 0.021, -2.0 + s * .26}, paper, {.rot = vec3{0, i * 0.18 + s, 0}}));
  set->add(cylN(0.19, 0.15, 0.4, {-3.1, 0.2, -0.55}, paint("#394550", .7), 18));
  set->add(bx({0.7, 1.1, 0.05}, {-2.7, 1.95, -2.62}, dark)); // dark board behind whiteboard edge
  set->add(bx({1.15, 0.1, 0.45}, {0.35, 3.03, 0.2}, glow("#ffe9c0", 1.4)));
  w->add(bake(set));
  w->lamps = {{{-1.6, 2.7, -0.2}, hex("#ffd4a0"), 0.60, 10}, {{1.6, 2.7, 0.2}, hex("#ffd4a0"), 0.52, 10}, {{-1.45, 1.3, -1.9}, hex("#ffb45e"), 0.55, 5}};
  w->nearShadow = {{0, 1, -1}, 11};
  c.w = w; return c;
}

// ------------------------------------------------------------------ STAFF KITCHEN
struct Kit {
  std::shared_ptr<World> w;
  N door; N timer03, timer00;
};

static Kit kitchen() {
  Kit k; auto w = k.w = std::make_shared<World>("office");
  Look& L = w->look; L.sat = 1.06; L.vig = 0.12;
  breathe(*w, {.place = "room", .strength = 0.5});
  Mat floor = pat("#d9d2c2", Pat::Block, .56, .56, .5, "#3e3a34");
  Mat wallTop = paint("#e3e7d6", .95), wallLow = paint("#7fa595", .9), trim = paint("#f4f0e2", .85);
  Mat wood = pat("#c9a274", Pat::Planks, 1.6, .2, .35, "#6b4c2c");
  Mat counterTop = pat("#6d6f72", Pat::Speckle, .9, .9, .15, "#3c3f42");
  Mat cab = paint("#6f927f", .8), cabDark = paint("#5a7a69", .8), steel = paint("#c3cad0", .3);
  N set = group();
  set->add(bx({8.0, 0.2, 8.6}, {0, -0.1, 1.0}, floor));
  set->add(wall(-3.7, 3.7, 0, 3.1, -2.68, {{-3.28, 1.52, -2.02, 2.48}}, 0.14, wallTop));
  set->add(bx({0.14, 3.1, 8.0}, {-3.77, 1.55, 1.1}, wallTop));
  set->add(bx({0.14, 3.1, 8.0}, {3.77, 1.55, 1.1}, wallTop));
  set->add(bx({7.7, 0.12, 8.2}, {0, 3.16, 1.0}, paint("#f2efe4", .95)));
  // two ceiling light panels
  for (double x : {-1.3, 1.5}) { set->add(bx({1.9, 0.06, 0.65}, {x, 3.08, 0.2}, glow("#fff6dc", 1.6))); set->add(bx({2.02, 0.05, 0.78}, {x, 3.1, 0.2}, paint("#d8d5ca", .8))); }
  // wall tiles (lower band, thin boxes) along visible wall behind counter and side
  for (int i = 0; i < 22; i++) {
    double x = -3.35 + i * 0.315; set->add(bx({0.30, 0.30, 0.03}, {x, 1.28, -2.65}, paint(i % 2 ? "#eef2e6" : "#dfe8dd", .6)));
    set->add(bx({0.30, 0.30, 0.03}, {x, 1.59, -2.65}, paint(i % 2 ? "#e3ebdf" : "#eef2e6", .6)));
  }
  set->add(bx({7.4, 0.12, 0.05}, {0, 1.08, -2.65}, trim)); set->add(bx({7.4, 0.1, 0.05}, {0, 1.78, -2.65}, trim));
  // floor skirting
  set->add(bx({7.36, 0.12, 0.04}, {0, 0.06, -2.6}, trim));
  // window frame + night picture (left)
  set->add(decal(texWindowNight(), 1.4, 1.06, {-2.65, 2.0, -2.665}, DecalOpt{.emit = 0.55}));
  set->add(bx({1.5, 0.09, 0.1}, {-2.65, 2.56, -2.6}, trim)); set->add(bx({1.5, 0.09, 0.12}, {-2.65, 1.44, -2.6}, trim));
  set->add(bx({0.09, 1.2, 0.1}, {-3.38, 2.0, -2.6}, trim)); set->add(bx({0.09, 1.2, 0.1}, {-1.92, 2.0, -2.6}, trim));
  set->add(bx({0.06, 1.04, 0.06}, {-2.65, 2.0, -2.58}, trim)); set->add(bx({1.3, 0.06, 0.06}, {-2.65, 2.0, -2.58}, trim));
  set->add(bx({1.6, 0.05, 0.2}, {-2.65, 1.38, -2.52}, trim));
  // a little plant + bottle on the sill
  set->add(cylN(0.09, 0.07, 0.12, {-3.05, 1.47, -2.45}, paint("#b65f3e", .8), 16));
  for (int i = 0; i < 4; i++) { double a = i * 1.6; set->add(ball(0.085, {-3.05 + std::cos(a) * .06, 1.57 + (i % 2) * .05, -2.45 + std::sin(a) * .04}, paint("#3e7c4e", .9))); }
  set->add(cylN(0.04, 0.045, 0.2, {-2.25, 1.52, -2.46}, glassM("#7fc7a0"), 16));

  // counters: lower cabinets + top from x=-3.4 to 2.95 (against back wall)
  set->add(bx({6.4, 0.86, 0.72}, {-0.22, 0.43, -2.24}, cab, {.r = .02}));
  set->add(bx({6.52, 0.09, 0.8}, {-0.22, 0.925, -2.22}, counterTop, {.r = .02}));
  // cabinet doors & handles
  for (int i = 0; i < 8; i++) {
    double x = -3.05 + i * 0.78;
    set->add(bx({0.68, 0.66, 0.035}, {x, 0.45, -1.865}, cabDark, {.r = .025}));
    set->add(bx({0.3, 0.03, 0.035}, {x, 0.72, -1.84}, steel, {.r = .01}));
  }
  // sink under window
  set->add(bx({0.95, 0.04, 0.58}, {-2.6, 0.965, -2.2}, paint("#9aa2a8", .3), {.r = .02}));
  set->add(bx({0.8, 0.05, 0.44}, {-2.6, 0.95, -2.2}, paint("#3a4248", .5), {.r = .02}));
  set->add(barN({-2.6, 0.96, -2.52}, {-2.6, 1.26, -2.52}, 0.035, steel));
  set->add(mesh(torusGeo(0.13, 0.032, 8, 24, PI), steel, {-2.6, 1.24, -2.4}, euler(PI / 2, 0, 0)));
  set->add(cylN(0.05, 0.06, 0.22, {-2.02, 1.05, -2.36}, paint("#7ac7a1", .5), 16)); // dish soap

  // upper cabinets from x=-1.7 to 2.9
  set->add(bx({4.6, 0.85, 0.42}, {0.6, 2.27, -2.46}, cab, {.r = .02}));
  for (int i = 0; i < 5; i++) {
    double x = -1.24 + i * 0.92;
    set->add(bx({0.85, 0.76, 0.035}, {x, 2.27, -2.235}, cabDark, {.r = .025}));
    set->add(bx({0.035, 0.24, 0.04}, {x + 0.33, 2.1, -2.2}, steel, {.r = .01}));
  }
  // little shelf with jars at left wall above window? keep clean.

  // fridge on the right
  set->add(bx({0.95, 2.0, 0.82}, {3.18, 1.0, -2.22}, paint("#dfe6e6", .45), {.r = .06}));
  set->add(bx({0.9, 0.035, 0.03}, {3.18, 1.38, -1.79}, paint("#98a4aa", .4)));
  set->add(bx({0.05, 0.5, 0.05}, {2.83, 1.62, -1.77}, steel, {.r = .02})); set->add(bx({0.05, 0.42, 0.05}, {2.83, 1.05, -1.77}, steel, {.r = .02}));
  // magnets + notes on fridge
  Mat noteM[4] = {paint("#ffd45e", .9), paint("#ff9d8a", .9), paint("#a8d8ff", .9), paint("#f4f0e0", .9)};
  for (int i = 0; i < 5; i++) set->add(bx({0.16 + (i % 2) * .05, 0.2 + (i % 3) * .03, 0.012}, {3.08 + (i % 3) * .16, 1.75 - (i / 3) * .28, -1.795}, noteM[i % 4], {.rot = vec3{0, 0, (i - 2) * 0.09}}));
  for (int i = 0; i < 4; i++) set->add(ball(0.035, {2.96 + i * .17, 1.86 - (i % 2) * .3, -1.78}, glow(i % 2 ? "#ff5a4a" : "#57b6ff", 1.2)));

  // wall clock
  set->add(cylN(0.27, 0.27, 0.045, {1.05, 2.58, -2.63}, paint("#2a333a", .5), 28, euler(PI / 2, 0, 0)));
  set->add(decal(texClock2(), 0.5, 0.5, {1.05, 2.58, -2.59}, DecalOpt{.emit = 0.3}));
  // calendar / noticeboard on right wall? small poster near fridge
  set->add(bx({0.5, 0.66, 0.03}, {2.28, 2.05, -2.65}, paint("#f0d27a", .85)));
  set->add(decal(texProductPoster(), 0.44, 0.56, {2.28, 2.05, -2.625}, DecalOpt{.emit = 0.12}));

  // ------------------------------------------------ microwave on the counter at x=-0.35
  const double MX = -0.35, MY = 1.16, MZ = -2.12; // body centre (w .64, h .42, d .44); base sits on the counter at y=0.95
  Mat mwBody = paint("#2c3037", .45), mwDark = paint("#15181d", .35);
  set->add(bx({0.64, 0.05, 0.44}, {MX, MY + 0.185, MZ}, mwBody));
  set->add(bx({0.64, 0.05, 0.44}, {MX, MY - 0.185, MZ}, mwBody));
  set->add(bx({0.64, 0.42, 0.05}, {MX, MY, MZ - 0.195}, mwBody));
  set->add(bx({0.05, 0.42, 0.44}, {MX - 0.295, MY, MZ}, mwBody));
  set->add(bx({0.17, 0.42, 0.44}, {MX + 0.235, MY, MZ}, mwBody));
  // cavity interior back plate: emissive warm light
  set->add(bx({0.44, 0.32, 0.02}, {MX - 0.075, MY, MZ - 0.15}, glow("#ffbf5e", 1.6)));
  // side walls of cavity
  set->add(bx({0.03, 0.34, 0.36}, {MX + 0.14, MY, MZ}, paint("#3a2f28", .8)));
  set->add(bx({0.44, 0.34, 0.035}, {MX - 0.075, MY, MZ - 0.16}, paint("#c9a05a", .5)));
  // turntable + plate of food
  N tt = group(); tt->pos = {MX - 0.075, MY - 0.155, MZ + 0.02}; set->add(tt);
  tt->add(cylN(0.155, 0.155, 0.018, {0, 0, 0}, glassM("#9fb0b8"), 28));
  tt->add(cylN(0.125, 0.105, 0.016, {0, 0.018, 0}, paint("#f2efe6", .45), 24));
  tt->add(cylN(0.092, 0.088, 0.038, {0, 0.068, 0}, paint("#c98a45", .8), 20));
  tt->add(cylN(0.098, 0.094, 0.03, {0, 0.102, 0}, paint("#5a3120", .85), 20));
  tt->add(bx({0.17, 0.018, 0.17}, {0.01, 0.124, 0}, paint("#f2c14e", .6), {.rot = vec3{0, 0.3, 0}}));
  tt->add(cylN(0.102, 0.098, 0.022, {0, 0.146, 0}, paint("#63a94a", .8), 20));
  tt->add(mesh(sphereGeo(0.10, 18, 8, 0, 2 * PI, 0, PI / 2), paint("#d9944a", .75), {0, 0.158, 0}));
  set->add(bx({0.32, 0.012, 0.02}, {MX - 0.075, MY - 0.10, MZ - 0.02}, paint("#6a4a2a", .8))); // rack line
  // keypad panel + decals on right front
  set->add(decal(texKeypad(), 0.15, 0.30, {MX + 0.235, MY - 0.03, MZ + 0.223}, DecalOpt{.emit = 0.55}));
  // brand strip under door
  set->add(bx({0.44, 0.06, 0.015}, {MX - 0.075, MY - 0.19, MZ + 0.222}, paint("#3b4048", .5)));
  // timer decals
  Tex t03 = texTimer("0:03"), t00 = texTimer("0:00");
  k.timer03 = decal(t03, 0.115, 0.05, {MX + 0.235, MY + 0.16, MZ + 0.225}, DecalOpt{.emit = 1.6});
  k.timer00 = decal(t00, 0.115, 0.05, {MX + 0.235, MY + 0.16, MZ + 0.225}, DecalOpt{.emit = 1.6});
  k.timer00->visible = false;
  set->add(k.timer03); set->add(k.timer00);

  // door hinge group at left front edge; leaf extends +x, closed at ry=0, opens to negative ry (toward the viewer)
  k.door = group(); k.door->pos = {MX - 0.295, MY, MZ + 0.225}; k.door->cast = true; k.door->dynamic = true;
  k.door->add(bx({0.47, 0.38, 0.035}, {0.245, 0, 0.02}, mwDark, {.r = .03}));
  k.door->add(bx({0.36, 0.27, 0.012}, {0.245, 0, 0.048}, paint("#121a1e", .25)));
  // window in the door: slightly visible warm interior? kept dark glass
  k.door->add(bx({0.05, 0.3, 0.045}, {0.455, 0, 0.06}, steel, {.r = .02}));
  set->add(k.door);

  // counter clutter to the right of the microwave
  // fruit bowl
  set->add(cylN(0.26, 0.15, 0.12, {0.45, 1.02, -2.16}, paint("#d8c49a", .6), 24));
  for (int i = 0; i < 4; i++) { double a = i * 1.6 + .4; set->add(ball(0.085, {0.45 + std::cos(a) * .11, 1.1 + (i % 2) * .045, -2.16 + std::sin(a) * .1}, paint(i % 2 ? "#f2912e" : "#e8553a", .5))); }
  // kettle
  set->add(cylN(0.13, 0.16, 0.24, {1.05, 1.08, -2.28}, steel, 24));
  set->add(mesh(coneGeo(0.13, 0.1, 24, true), steel, {1.05, 1.25, -2.28}));
  set->add(barN({1.15, 1.1, -2.28}, {1.3, 1.2, -2.28}, 0.035, steel));
  set->add(mesh(torusGeo(0.12, 0.022, 6, 20, PI), paint("#2a2f36", .5), {1.05, 1.25, -2.28}, euler(0, PI / 2, 0)));
  // toaster
  set->add(bx({0.34, 0.24, 0.22}, {1.62, 1.05, -2.3}, paint("#d9d4c6", .35), {.r = .05}));
  set->add(bx({0.2, 0.03, 0.03}, {1.78, 1.02, -2.18}, paint("#3a3f46", .4)));
  set->add(bx({0.16, 0.06, 0.03}, {1.62, 1.0, -2.18}, paint("#40352c", .8)));
  // paper towel roll
  set->add(cylN(0.085, 0.085, 0.3, {2.12, 1.12, -2.4}, paint("#f4f0e2", .9), 20));
  set->add(cylN(0.03, 0.03, 0.34, {2.12, 1.12, -2.4}, paint("#b8ab92", .8), 12));
  // knife block + cutting board
  set->add(bx({0.08, 0.34, 0.2}, {2.52, 1.15, -2.34}, paint("#8a5f3c", .75), {.rot = vec3{0, 0, -0.15}}));
  for (int i = 0; i < 4; i++) set->add(barN({2.48 + i * .03, 1.32, -2.36 + i * .05}, {2.42 + i * .03, 1.5, -2.36 + i * .05}, 0.025, paint("#2a2d33", .4)));

  // hanging utensils on a rail between upper cabinets and backsplash
  set->add(barN({-1.55, 1.72, -2.38}, {2.75, 1.72, -2.38}, 0.03, steel));
  for (int i = 0; i < 6; i++) { double x = -1.3 + i * .72; set->add(barN({x, 1.72, -2.38}, {x, 1.48, -2.38}, 0.022, steel)); if (i % 2 == 0) set->add(ball(0.075, {i == 2 ? x + 0.30 : x, 1.44, -2.36}, paint("#3a3f46", .5))); else set->add(bx({0.09, 0.2, 0.02}, {x, 1.44, -2.37}, paint("#b8c0c4", .35))); }
  // washing-up liquid? small tea towel draped from oven handle? no oven; add lower cabinet knobs already.
  // table right with wooden top & two stools? unnecessary, keep an open floor for the actors.
  // a red fire extinguisher on the left wall for colour
  set->add(cylN(0.11, 0.11, 0.46, {-3.5, 1.1, -1.2}, paint("#c93a2a", .5), 20));
  set->add(cylN(0.07, 0.07, 0.12, {-3.5, 1.37, -1.2}, paint("#2a2e34", .5), 16));
  set->add(barN({-3.5, 1.42, -1.2}, {-3.44, 1.56, -1.2}, 0.025, paint("#2a2e34", .5)));

  w->add(bake(set));
  w->lamps = {{{-1.4, 2.85, -0.5}, hex("#fff0d2"), 0.75, 11}, {{1.5, 2.85, -0.5}, hex("#fff0d2"), 0.7, 11}, {{-0.35, 1.35, -1.95}, hex("#ffb45e"), 0.35, 4}};
  w->nearShadow = {{0, 1, -1}, 10};
  k.w = w; return k;
}

// helper: open a door from 0 to -1.28 rad starting at t0 over dur, then hold
static void openDoor(World& w, N door, double t0, double dur, double angle = -1.3) {
  w.tick([door, t0, dur, angle](double t, World&) { door->rot = euler(0, angle * sio(seg(t, t0, t0 + dur)), 0); });
}
// helper: a plate with a burger and steam on a counter
static N burgerOnCounter(World& w, vec3 p, bool steam = true) {
  N g = group(); g->pos = p; w.add(g);
  g->add(cylN(0.17, 0.14, 0.022, {0, 0.011, 0}, paint("#f4f0e6", .4), 28));
  g->add(cylN(0.155, 0.155, 0.008, {0, 0.026, 0}, paint("#e2ddd2", .5), 28));
  g->add(cylN(0.11, 0.105, 0.045, {0, 0.055, 0}, paint("#c98a45", .7), 24)); // bottom bun
  g->add(cylN(0.115, 0.11, 0.035, {0, 0.095, 0}, paint("#5a3120", .8), 24)); // patty
  g->add(bx({0.19, 0.02, 0.19}, {0.01, 0.115, 0}, paint("#f2c14e", .6), {.rot = vec3{0, 0.3, 0}})); // cheese
  g->add(cylN(0.12, 0.115, 0.025, {0, 0.135, 0}, paint("#63a94a", .8), 24)); // lettuce
  g->add(mesh(sphereGeo(0.115, 20, 10, 0, 2 * PI, 0, PI / 2), paint("#d9944a", .7), {0, 0.15, 0})); // top bun
  for (int i = 0; i < 5; i++) { double a = i * 1.26; g->add(ball(0.008, {std::cos(a) * .05, 0.21 + 0.015 * std::cos(a * 2), std::sin(a) * .05}, paint("#f6e4b8", .6))); }
  if (steam) {
    N s1 = ball(0.035, {0, 0.28, 0}, alphaM("#ffffff", .38));
    N s2 = ball(0.028, {0.03, 0.34, 0}, alphaM("#ffffff", .3));
    N s3 = ball(0.022, {-0.02, 0.4, 0}, alphaM("#ffffff", .24));
    s1->cast = s2->cast = s3->cast = false; g->add(s1, s2, s3);
    w.tick([s1, s2, s3, p](double t, World&) {
      double u = std::fmod(t * 0.55, 1.0);
      s1->pos = {p.x + 0.03 * std::sin(t * 2.2), p.y + 0.28 + u * .34, p.z + 0.02 * std::cos(t * 1.7)}; s1->scl = {1, 1.2, 1};
      double u2 = std::fmod(t * 0.55 + .33, 1.0); s2->pos = {p.x - 0.03 + 0.03 * std::sin(t * 1.9 + 1), p.y + 0.28 + u2 * .36, p.z}; s2->scl = {1, 1.2, 1};
      double u3 = std::fmod(t * 0.55 + .66, 1.0); s3->pos = {p.x + 0.01 + 0.03 * std::sin(t * 2.4 + 2), p.y + 0.28 + u3 * .38, p.z + 0.02}; s3->scl = {1, 1.25, 1};
    });
  }
  return g;
}


// ================================================================== SHOTS (v2 revision)
static N tripodGear(World& w, Tex screenTex, vec3 at) {
  N g = group(); g->pos = at; w.add(g);
  Mat steel = paint("#9aa4ae", .35), dark = paint("#232930", .6), yel = paint("#e0a72e", .6);
  vec3 apex{0, 1.22, 0};
  g->add(barN(apex, {0.42, 0.0, 0.34}, 0.045, dark));
  g->add(barN(apex, {-0.42, 0.0, 0.34}, 0.045, dark));
  g->add(barN(apex, {0.0, 0.0, -0.46}, 0.045, dark));
  g->add(barN({0.24, 0.62, 0.19}, {-0.24, 0.62, 0.19}, 0.03, steel));
  g->add(cylN(0.07, 0.1, 0.12, {0, 1.25, 0}, steel, 16));
  g->add(bx({0.52, 0.34, 0.13}, {0, 1.43, 0}, dark, {.r = .04}));
  g->add(bx({0.5, 0.1, 0.04}, {0, 1.25, 0.04}, paint("#3b4148", .5), {.r = .02}));
  g->add(decal(screenTex, 0.42, 0.235, {0, 1.44, 0.07}, DecalOpt{.emit = 1.35}));
  for (int i = 0; i < 2; i++) g->add(cylN(0.022, 0.022, 0.03, {0.19, 1.36 + i * 0.09, 0.075}, steel, 12, euler(PI / 2, 0, 0)));
  g->add(ball(0.012, {0.19, 1.5, 0.08}, glow("#ff5a3a", 3)));
  g->add(ball(0.012, {-0.19, 1.3, 0.08}, glow("#5aff9b", 3)));
  g->add(barN({0.13, 1.6, -0.02}, {0.13, 1.95, -0.02}, 0.025, steel));
  g->add(mesh(torusGeo(0.14, 0.022, 6, 24), glow("#8fe6ff", 0.8), {0.13, 2.05, -0.02}, euler(0.2, 0.5, 0)));
  g->add(mesh(torusGeo(0.08, 0.018, 6, 20), glow("#8fe6ff", 0.8), {0.13, 1.83, -0.02}, euler(0.2, 0.5, 0)));
  g->add(bx({0.32, 0.16, 0.22}, {0.27, 0.08, 0.1}, yel, {.r = .03}));
  g->add(bx({0.1, 0.05, 0.02}, {0.27, 0.12, 0.215}, paint("#20252b", .6)));
  std::vector<vec3> pts; for (int i = 0; i <= 12; i++) { double u = i / 12.0; pts.push_back({0.2 + 0.1 * std::sin(u * 5) - 0.06 * u, 0.16 + 1.06 * std::pow(u, 1.6), 0.13 + 0.25 * std::sin(u * PI)}); }
  g->add(mesh(tubeGeo(pts, 0.018, 8), paint("#1c1f24", .7)));
  return g;
}

static N burgerOnly() {
  N g = group();
  g->add(cylN(0.105, 0.1, 0.045, {0, 0.023, 0}, paint("#c98a45", .7), 24));
  g->add(cylN(0.11, 0.105, 0.035, {0, 0.063, 0}, paint("#5a3120", .8), 24));
  g->add(bx({0.18, 0.02, 0.18}, {0.01, 0.084, 0}, paint("#f2c14e", .6), {.rot = vec3{0, 0.3, 0}}));
  g->add(cylN(0.115, 0.11, 0.025, {0, 0.104, 0}, paint("#63a94a", .8), 24));
  g->add(mesh(sphereGeo(0.11, 20, 10, 0, 2 * PI, 0, PI / 2), paint("#d9944a", .7), {0, 0.118, 0}));
  return g;
}

// ------------------------------------------------------------------ 1. hook
static std::shared_ptr<World> hookShot() {
  Out o = outback({0, 0, 0}, false); auto w = o.w;
  vec3 feed{0, 12.05, 4.36};
  w->tick([o](double t, World& W) {
    double env = sio(seg(t, 1.3, 1.55)) * (1.0 - sio(seg(t, 1.9, 2.6)));
    o.dishEl->rot = euler(0.62 + 0.018 * env * std::sin(t * 36), 0, 0);
    o.dishAz->rot = euler(0, 0.02 * env * std::sin(t * 29 + 1), 0);
    if (t > 0.28 && t < 0.62) W.flash = std::max(W.flash, 0.2 * std::exp(-std::pow((t - 0.38) / 0.1, 2)));
  });
  auto star = std::make_shared<Star>(12, true, "#c8f8ff"); w->add(star->node);
  auto star2 = std::make_shared<Star>(8, true, "#ffe9c2"); w->add(star2->node);
  w->lateTick([star, star2, feed](double t, const World& W) {
    double k = 0.95 * std::exp(-std::pow((t - 0.38) / 0.11, 2)) + 0.65 * std::exp(-std::pow((t - 1.55) / 0.10, 2)) + 0.35 * std::exp(-std::pow((t - 1.95) / 0.12, 2));
    star->show(sat(k), feed, 1.25, W, t * 0.9);
    double k2 = 0.5 * std::exp(-std::pow((t - 0.42) / 0.12, 2)) + 0.4 * std::exp(-std::pow((t - 1.6) / 0.12, 2));
    star2->show(sat(k2), vec3{7.5, 17.0, -3.0}, 1.0, W, t * 0.5);
  });
  addWave(*w, {1.5, 16.4, 1.0}, feed, 1.35, 2.35, 1, 0.07, 0.36, 0.1, "#aeeeff", 0.0);
  w->lamps.push_back({feed, hex("#9fe9ff"), 2.4, 10});
  w->camera = cameraPath({{.t = 0, .p = {8.6, 1.9, 20.6}, .look = vec3{0.0, 6.9, 0}, .fov = 58, .creep = 0.05},
                          {.t = 2.7, .p = {7.4, 2.6, 18.8}, .look = vec3{0.0, 7.3, 0}, .fov = 58, .move = 2.4, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 2. seventeen
static std::shared_ptr<World> seventeenShot() {
  Ctrl c = controlRoom(); auto w = c.w; c.years->visible = true;
  auto max = cast(*w, "max", {-0.55, 0, -0.95});
  auto ivy = cast(*w, "ivy", {0.56, 0, -0.90});
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.15, 0.55}});
  max->key({.t = 1.55, .dur = 0.3, .face = "tired", .pose = "think", .gaze = vec2{0.2, 0.15}, .yaw = 0.35, .tilt = -4, .sweat = 0.5, .handR = vec2{118, -22}});
  max->key({.t = 2.2, .dur = 0.28, .face = "suspicious", .pose = "point", .gaze = vec2{0.25, 0.45}, .yaw = 0.2, .tilt = 3, .handR = vec2{100, -35}});
  max->key({.t = 2.75, .dur = 0.25, .face = "tired", .pose = "relaxed", .gaze = vec2{0.15, 0.1}, .yaw = 0.45, .tilt = -3});
  max->blink({0.7, 1.8, 2.55}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{0.05, 0.42}, .yaw = -0.25});
  ivy->key({.t = 0.75, .dur = 0.3, .face = "deadpan", .pose = "shrug", .gaze = vec2{-0.1, 0.2}, .tilt = 4, .handL = vec2{-95, -35}, .handR = vec2{70, -20}});
  ivy->key({.t = 1.7, .dur = 0.3, .face = "tired", .pose = "relaxed", .gaze = vec2{-0.25, 0.1}, .yaw = -0.45, .tilt = -3, .sweat = 0.4});
  ivy->key({.t = 2.35, .dur = 0.3, .face = "suspicious", .pose = "think", .gaze = vec2{0.1, 0.4}, .yaw = -0.15, .tilt = 2});
  ivy->blink({0.45, 1.55, 2.6}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {2.35, 1.52, 3.35}, .look = vec3{0.15, 1.42, -1.2}, .fov = 56, .creep = 0.05},
                          {.t = 3.15, .p = {1.92, 1.48, 2.90}, .look = vec3{0.1, 1.4, -1.2}, .fov = 56, .move = 2.95, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 3. listen (close on feed)
static std::shared_ptr<World> listenShot() {
  Out o = outback({0, 0, 0}, false); auto w = o.w;
  vec3 feed{0, 12.05, 4.36};
  addWave(*w, {1.2, 16.6, 0.6}, feed, 1.0, 2.55, 1, 0.09, 0.42, 0.15, "#aef2ff");
  auto star = std::make_shared<Star>(12, true, "#c8f8ff"); w->add(star->node);
  w->lateTick([star, feed](double t, const World& W) {
    double k = 0.7 * std::exp(-std::pow((t - 0.25) / 0.12, 2)) + 1.0 * std::exp(-std::pow((t - 2.32) / 0.10, 2)) + 0.55 * std::exp(-std::pow((t - 2.68) / 0.12, 2));
    star->show(sat(k), feed, 1.15, W, t * 0.8);
  });
  w->lamps.push_back({feed, hex("#9fe9ff"), 1.8, 7});
  w->camera = cameraPath({{.t = 0, .p = {2.6, 6.4, 10.0}, .look = vec3{0.0, 11.6, 4.5}, .fov = 50, .creep = 0.05},
                          {.t = 3.0, .p = {1.95, 7.25, 8.8}, .look = vec3{0.0, 11.8, 4.5}, .fov = 48, .move = 2.75, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 4. blip
static std::shared_ptr<World> blipShot() {
  Out o = outback({0, 0, 0}, false); auto w = o.w;
  vec3 feed{0, 12.05, 4.36};
  auto starA = std::make_shared<Star>(14, true, "#d8f6ff"); w->add(starA->node);
  auto starB = std::make_shared<Star>(10, true, "#bdf4ff"); w->add(starB->node);
  w->lateTick([starA, starB, feed](double t, const World& W) {
    double kA = 1.0 * std::exp(-std::pow((t - 0.35) / 0.14, 2)) + 0.5 * std::exp(-std::pow((t - 0.62) / 0.12, 2));
    starA->show(sat(kA), vec3{11.0, 18.0, -16.0}, 1.35, W, t * 0.9);
    double kB = 1.05 * std::exp(-std::pow((t - 1.12) / 0.10, 2)) + 0.45 * std::exp(-std::pow((t - 1.32) / 0.10, 2));
    starB->show(sat(kB), feed, 1.10, W, t * 0.7);
  });
  addWave(*w, {11.0, 18.0, -16.0}, feed, 0.32, 1.18, 1, 0.12, 0.5, 0.05, "#bdf4ff");
  w->camera = cameraPath({{.t = 0, .p = {-8.0, 7.5, 23.0}, .look = vec3{5.0, 14.0, -7.0}, .fov = 40, .creep = 0.04},
                          {.t = 0.58, .p = {-6.6, 6.8, 22.2}, .look = vec3{4.4, 13.4, -6.2}, .fov = 42, .move = 0.55, .ease = "soft"},
                          {.t = 1.6, .p = {7.5, 2.8, 19.1}, .look = vec3{0.0, 8.2, 0.0}, .fov = 56, .move = 0.98, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 5. screen
static std::shared_ptr<World> screenShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  auto max = cast(*w, "max", {-0.45, 0, -0.88});
  w->tick([sp = c.spike](double t, World&) {
    sp->visible = (t >= 0.12 && t <= 0.55) || (t >= 0.98 && t <= 1.26);
  });
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.1, 0.55}, .pitch = -0.1, .lean = 3});
  max->key({.t = 0.2, .dur = 0.14, .ease = "back", .face = "spot", .pose = "relaxed", .gaze = vec2{0.1, 0.6}, .pitch = -0.15, .lean = 5, .pop = 1});
  max->key({.t = 0.62, .dur = 0.2, .face = "suspicious", .pose = "think", .gaze = vec2{0.1, 0.55}, .pitch = -0.1, .lean = 4});
  max->key({.t = 1.05, .dur = 0.15, .ease = "back", .face = "surprised", .gaze = vec2{0.1, 0.58}, .pitch = -0.14, .tilt = -4, .pop = 1});
  max->key({.t = 1.55, .dur = 0.2, .face = "surprised", .gaze = vec2{0.05, 0.5}, .tilt = 3});
  max->key({.t = 2.45, .dur = 0.16, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.1, 0.42}, .pitch = 0.02, .tilt = -5, .pop = 1});
  max->blink({0.75, 1.7, 2.7}); max->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.92, 1.62, 3.30}, .look = vec3{-0.45, 2.0, -2.6}, .fov = 52, .creep = 0.04},
                          {.t = 2.55, .p = {0.70, 1.60, 3.08}, .look = vec3{-0.45, 1.97, -2.6}, .fov = 50, .move = 2.25, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 6. calendar
static std::shared_ptr<World> calendarShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  N cal = group(); cal->pos = {2.02, 2.04, -2.60}; w->add(cal);
  Mat paper = paint("#f4eedf", .85), red = paint("#c23a2c", .7), ink = paint("#41505a", .8), pale = paint("#e7dfcd", .85);
  cal->add(bx({0.68, 0.86, 0.035}, {0, 0, 0}, paper, {.r = .02}));
  cal->add(bx({0.68, 0.15, 0.04}, {0, 0.345, 0.004}, red, {.r = .01}));
  cal->add(bx({0.62, 0.02, 0.045}, {0, 0.08, 0.006}, ink));
  for (int r = 0; r < 4; r++) for (int col = 0; col < 3; col++) {
    double x = -0.2 + col * 0.2, y = 0.03 - r * 0.15;
    bool mark = (r == 1 && col == 1) || (r == 2 && col == 0);
    cal->add(bx({0.17, 0.125, 0.012}, {x, y, 0.022}, mark ? paint("#ffd9cf", .7) : pale, {.r = .01}));
    if (mark) cal->add(mesh(torusGeo(0.055, 0.010, 6, 20), red, {x, y, 0.04}, euler(PI / 2, 0, 0)));
    cal->add(bx({0.07, 0.018, 0.01}, {x - 0.03, y + 0.035, 0.035}, ink));
  }
  cal->add(ball(0.022, {0, 0.42, 0.03}, glow("#f2e9d8", 1.2)));
  // flipping pages hinged at the top
  N pg1 = group(); pg1->pos = {0, 0.30, 0.03}; cal->add(pg1);
  pg1->add(bx({0.62, 0.30, 0.008}, {0, -0.15, 0}, paint("#fff8ea", .85), {.r = .01}));
  N pg2 = group(); pg2->pos = {0, 0.30, 0.04}; cal->add(pg2);
  pg2->add(bx({0.62, 0.30, 0.008}, {0, -0.15, 0}, paint("#f8f1e0", .85), {.r = .01}));
  w->tick([pg1, pg2](double t, World&) {
    double a1 = 2.55 * sio(seg(t, 0.20, 0.55));
    double a2 = 2.55 * sio(seg(t, 0.92, 1.28));
    pg1->rot = euler(-a1, 0, 0);
    pg2->rot = euler(-a2, 0, 0);
  });
  w->camera = cameraPath({{.t = 0, .p = {1.93, 2.0, 0.28}, .look = vec3{2.02, 2.04, -2.6}, .fov = 40, .creep = 0.04},
                          {.t = 2.25, .p = {1.98, 2.01, 0.00}, .look = vec3{2.02, 2.04, -2.6}, .fov = 38, .move = 2.05, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 7. high-five
static std::shared_ptr<World> highfiveShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  auto max = cast(*w, "max", {-0.44, 0, -0.92});
  auto ivy = cast(*w, "ivy", {0.44, 0, -0.92});
  auto star = std::make_shared<Star>(8, true, "#fff6df"); w->add(star->node);
  w->lateTick([star](double t, const World& W) {
    double k = std::exp(-std::pow((t - 0.72) / 0.055, 2)) + 0.8 * std::exp(-std::pow((t - 0.98) / 0.055, 2));
    star->show(sat(k), vec3{0.0, 1.86, -0.80}, 0.70, W, t * 2.0);
  });
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.2, 0.5}});
  max->key({.t = 0.32, .dur = 0.2, .face = "grin", .pose = "relaxed", .gaze = vec2{0.2, 0.0}, .yaw = 0.35, .tilt = -3});
  max->key({.t = 0.58, .dur = 0.10, .ease = "back", .face = "happy", .pose = "relaxed", .gaze = vec2{0.15, 0.0}, .lean = 4, .handL = vec2{-175, -122}, .handR = vec2{146, -202}});
  max->key({.t = 0.72, .dur = 0.10, .ease = "back", .face = "happy", .lean = 6, .handL = vec2{-182, -128}, .handR = vec2{156, -212}});
  max->key({.t = 0.96, .dur = 0.09, .ease = "back", .face = "laugh", .lean = 4, .handL = vec2{-186, -138}, .handR = vec2{156, -208}, .pop = 1});
  max->key({.t = 1.14, .dur = 0.16, .ease = "soft", .face = "laugh", .lean = -2, .handL = vec2{-190, -150}, .handR = vec2{168, -180}, .pop = 1});
  max->key({.t = 1.5, .dur = 0.25, .face = "grin", .lean = 0, .handL = vec2{-84, -76}, .handR = vec2{84, -78}});
  max->blink({0.35, 1.35}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{-0.2, 0.5}});
  ivy->key({.t = 0.34, .dur = 0.2, .face = "grin", .pose = "relaxed", .gaze = vec2{-0.2, 0.0}, .yaw = -0.35, .tilt = 3});
  ivy->key({.t = 0.60, .dur = 0.10, .ease = "back", .face = "happy", .pose = "relaxed", .gaze = vec2{-0.15, 0.0}, .lean = 4, .handL = vec2{-146, -202}, .handR = vec2{175, -122}});
  ivy->key({.t = 0.74, .dur = 0.10, .ease = "back", .face = "happy", .lean = 6, .handL = vec2{-156, -212}, .handR = vec2{182, -128}});
  ivy->key({.t = 0.98, .dur = 0.09, .ease = "back", .face = "laugh", .lean = 4, .handL = vec2{-156, -208}, .handR = vec2{186, -138}, .pop = 1});
  ivy->key({.t = 1.16, .dur = 0.16, .ease = "soft", .face = "laugh", .lean = -2, .handL = vec2{-168, -180}, .handR = vec2{190, -150}, .pop = 1});
  ivy->key({.t = 1.52, .dur = 0.25, .face = "grin", .lean = 0, .handL = vec2{-84, -78}, .handR = vec2{84, -76}});
  ivy->blink({0.38, 1.38}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.48, 3.05}, .look = vec3{0.0, 1.42, -0.92}, .fov = 50, .creep = 0.04},
                          {.t = 1.95, .p = {0.0, 1.46, 2.72}, .look = vec3{0.0, 1.42, -0.92}, .fov = 48, .move = 1.65, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 8. lightning
static std::shared_ptr<World> lightningShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  auto max = cast(*w, "max", {-0.58, 0, -0.92});
  auto ivy = cast(*w, "ivy", {0.58, 0, -0.88});
  w->tick([no = c.noMatch](double t, World& W) {
    no->visible = t > 1.10;
    if (t > 0.56 && t < 0.90) { double u = (t - 0.73) / 0.17; W.flash = std::max(W.flash, 0.10 * (1.0 - std::fabs(u))); }
  });
  max->key({.t = 0, .dur = 0, .face = "smug", .pose = "point", .gaze = vec2{0.2, 0.5}, .tilt = -3});
  max->key({.t = 0.34, .dur = 0.22, .face = "grin", .pose = "relaxed", .gaze = vec2{0.25, 0.45}, .tilt = 0});
  max->key({.t = 1.18, .dur = 0.2, .face = "suspicious", .pose = "think", .gaze = vec2{0.2, 0.45}, .tilt = 0});
  max->key({.t = 1.68, .dur = 0.24, .face = "deadpan", .gaze = vec2{0.25, 0.05}, .yaw = 0.4, .tilt = -3});
  max->key({.t = 2.2, .dur = 0.26, .face = "wince", .pose = "relaxed", .yaw = 0.15, .tilt = 4, .sweat = 0.5, .shake = 0.35});
  max->blink({0.55, 1.5, 2.05}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.1, 0.25}});
  ivy->key({.t = 0.5, .dur = 0.26, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{0.2, 0.4}, .tilt = 2});
  ivy->key({.t = 1.22, .dur = 0.15, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.15, 0.45}, .tilt = -4, .pop = 1});
  ivy->key({.t = 1.78, .dur = 0.24, .face = "suspicious", .pose = "shrug", .gaze = vec2{-0.15, 0.1}, .yaw = -0.34, .tilt = -5});
  ivy->key({.t = 2.05, .dur = 0.11, .face = "suspicious", .yaw = 0.28, .tilt = 5});
  ivy->key({.t = 2.2, .dur = 0.12, .face = "deadpan", .pose = "relaxed", .yaw = -0.22, .tilt = -3});
  ivy->key({.t = 2.45, .dur = 0.22, .face = "nervous", .yaw = -0.08, .tilt = 3, .sweat = 0.4});
  ivy->blink({0.7, 1.55, 2.3}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-2.35, 1.55, 3.25}, .look = vec3{0.05, 1.42, -1.15}, .fov = 56, .creep = 0.05},
                          {.t = 2.8, .p = {-1.84, 1.49, 2.86}, .look = vec3{0.0, 1.42, -1.15}, .fov = 56, .move = 2.55, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 9. focus (over the shoulder)
static std::shared_ptr<World> focusShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  auto max = cast(*w, "max", {-0.5, 0, -0.95});
  auto ivy = cast(*w, "ivy", {0.5, 0, -0.9});
  w->tick([local = c.local](double t, World&) { local->visible = t > 2.3; });
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.12, 0.55}, .pitch = -0.1, .lean = 4});
  max->key({.t = 1.85, .dur = 0.25, .face = "suspicious", .gaze = vec2{0.15, 0.58}, .pitch = -0.12, .tilt = -3, .lean = 5});
  max->key({.t = 2.38, .dur = 0.15, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.12, 0.5}, .pitch = -0.04, .tilt = 0, .pop = 1});
  max->key({.t = 2.86, .dur = 0.26, .ease = "back", .face = "smug", .pose = "point", .gaze = vec2{0.2, 0.42}, .yaw = 0.42, .pitch = -0.02, .tilt = -3, .handR = vec2{104, -34}});
  max->blink({0.45, 1.55, 2.75}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{-0.12, 0.55}, .pitch = -0.1, .lean = 4});
  ivy->key({.t = 1.9, .dur = 0.25, .face = "suspicious", .pose = "think", .gaze = vec2{-0.15, 0.58}, .pitch = -0.12, .tilt = 3, .lean = 5});
  ivy->key({.t = 2.42, .dur = 0.15, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.12, 0.48}, .pitch = -0.04, .tilt = 0, .pop = 1});
  ivy->key({.t = 2.9, .dur = 0.26, .face = "surprised", .gaze = vec2{-0.1, 0.38}, .yaw = -0.4, .tilt = 4});
  ivy->blink({0.5, 1.6, 2.78}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {1.85, 1.52, 4.05}, .look = vec3{0.15, 1.42, -1.2}, .fov = 48, .creep = 0.03},
                          {.t = 2.25, .p = {1.72, 1.50, 3.90}, .look = vec3{0.15, 1.42, -1.2}, .fov = 48, .move = 2.0, .creep = 0.03, .ease = "soft"},
                          {.t = 3.6, .p = {1.38, 1.45, 3.30}, .look = vec3{0.15, 1.42, -1.2}, .fov = 46, .move = 0.85, .creep = 0.03, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 10. monitor
static std::shared_ptr<World> monitorShot() {
  Out o = outback({-2.5, 0, -11}, false); auto w = o.w;
  tripodGear(*w, texLockup(), {0, 0, 4.5});
  N spool = group(); spool->pos = {-1.55, 0.18, 5.02}; w->add(spool);
  spool->add(cylN(0.17, 0.17, 0.13, {0, 0, 0}, paint("#3b4148", .6), 20, euler(PI / 2, 0, 0)));
  spool->add(cylN(0.075, 0.075, 0.16, {0, 0, 0}, paint("#8f5a32", .7), 16, euler(PI / 2, 0, 0)));
  spool->add(cylN(0.135, 0.135, 0.09, {0, 0, 0}, paint("#1a1e24", .8), 20, euler(PI / 2, 0, 0)));
  Mat cableM = paint("#15191e", .65);
  auto pt = [](double u) { return vec3{-1.38 + 1.64 * u, 0.075 + 0.11 * std::sin(u * PI) + 0.06 * (1.0 - u), 4.86 - 0.23 * u}; };
  std::vector<N> segs;
  for (int i = 0; i < 14; i++) {
    N seg = barN(pt(i / 14.0), pt((i + 1) / 14.0), 0.028, cableM);
    seg->visible = false; w->add(seg); segs.push_back(seg);
  }
  N plug = bx({0.10, 0.075, 0.13}, {0.28, 0.13, 4.62}, paint("#e0a72e", .5), {.r = .02});
  plug->visible = false; w->add(plug);
  auto star = std::make_shared<Star>(8, true, "#fff2c8"); w->add(star->node);
  w->lateTick([star](double t, const World& W) {
    double k = 0.9 * std::exp(-std::pow((t - 2.86) / 0.08, 2)) + 0.9 * std::exp(-std::pow((t - 3.48) / 0.10, 2));
    star->show(sat(k), vec3{0.0, 1.45, 4.66}, 0.68, W, t * 2.0);
  });
  auto max = cast(*w, "max", {-1.16, 0, 4.88});
  auto ivy = cast(*w, "ivy", {0.94, 0, 4.86});
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.42, -0.08}, .yaw = 0.24, .pitch = 0.18});
  max->key({.t = 0.90, .dur = 0.25, .face = "suspicious", .pose = "point", .gaze = vec2{0.38, -0.1}, .pitch = 0.12, .lean = 3, .handR = vec2{86, -48}});
  max->key({.t = 1.62, .dur = 0.20, .ease = "soft", .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.35, -0.55}, .yaw = 0.64, .pitch = 0.42, .lean = 9, .handR = vec2{28, -65}});
  max->key({.t = 2.10, .dur = 0.26, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.25, -0.5}, .yaw = 0.42, .pitch = 0.38, .lean = 7, .handR = vec2{34, -62}});
  max->key({.t = 2.75, .dur = 0.24, .face = "spot", .pose = "relaxed", .gaze = vec2{0.2, -0.05}, .yaw = 0.18, .pitch = 0.08, .tilt = -3, .lean = 2, .handR = vec2{44, -40}});
  max->key({.t = 3.25, .dur = 0.30, .face = "spot", .pose = "point", .gaze = vec2{0.22, -0.1}, .pitch = 0.06, .tilt = -4, .handR = vec2{96, -42}});
  max->blink({0.7, 1.9, 2.7, 3.45}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{-0.36, -0.08}, .yaw = -0.22, .pitch = 0.18});
  ivy->key({.t = 1.10, .dur = 0.28, .face = "deadpan", .pose = "handOnHip", .gaze = vec2{-0.3, -0.06}, .pitch = 0.14, .tilt = 3});
  ivy->key({.t = 1.85, .dur = 0.24, .face = "suspicious", .pose = "relaxed", .gaze = vec2{-0.3, -0.42}, .yaw = -0.32, .pitch = 0.36, .lean = 6, .handL = vec2{-24, -60}});
  ivy->key({.t = 2.35, .dur = 0.24, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.26, -0.35}, .yaw = -0.24, .pitch = 0.3, .lean = 4, .handL = vec2{-30, -55}});
  ivy->key({.t = 2.80, .dur = 0.22, .face = "spot", .pose = "relaxed", .gaze = vec2{-0.25, -0.05}, .yaw = -0.15, .pitch = 0.08, .tilt = 3});
  ivy->key({.t = 3.30, .dur = 0.24, .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.22, 0.0}, .yaw = -0.1, .pitch = 0.04, .tilt = 4});
  ivy->blink({0.95, 2.05, 3.05}); ivy->live(*w);
  w->tick([segs, plug](double t, World&) {
    for (size_t i = 0; i < segs.size(); i++) segs[i]->visible = t > 1.55 + 1.15 * (double)i / (double)segs.size();
    plug->visible = t > 2.66;
  });
  w->camera = cameraPath({{.t = 0, .p = {-2.55, 1.92, 9.35}, .look = vec3{0.15, 1.72, 4.55}, .fov = 50, .creep = 0.04},
                          {.t = 1.75, .p = {-2.15, 1.80, 8.55}, .look = vec3{0.05, 1.55, 4.60}, .fov = 49, .move = 1.65, .ease = "soft"},
                          {.t = 3.71, .p = {-1.42, 1.62, 7.55}, .look = vec3{-0.18, 1.33, 4.68}, .fov = 46, .move = 1.90, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 11. freq (screen insert)
static std::shared_ptr<World> freqShot() {
  Out o = outback({-2.5, 0, -11}, false); auto w = o.w;
  tripodGear(*w, texLockup(), {0, 0, 4.5});
  N found = decal(texFreq(), 0.42, 0.235, {0, 1.44, 4.575}, DecalOpt{.emit = 1.55, .offset = -5});
  found->visible = false; w->add(found);
  auto star = std::make_shared<Star>(8, true, "#fff2c8"); w->add(star->node);
  w->lateTick([star](double t, const World& W) {
    double k = 1.0 * std::exp(-std::pow((t - 0.16) / 0.09, 2)) + 0.8 * std::exp(-std::pow((t - 1.10) / 0.10, 2));
    star->show(sat(k), vec3{0.16, 1.5, 4.65}, 0.68, W, t * 2.0);
  });
  w->tick([found](double t, World& W) {
    found->visible = t > 0.12;
    if (t > 0.10 && t < 0.30) {
      double d = t - 0.12;
      found->pos = {0.03 * std::sin(d * 95.0) * std::exp(-d * 12.0), 1.44, 4.575};
      W.flash = std::max(W.flash, 0.11 * std::exp(-std::pow((t - 0.15) / 0.04, 2)));
    }
  });
  w->camera = cameraPath({{.t = 0, .p = {0.35, 1.48, 5.9}, .look = vec3{0.0, 1.43, 4.5}, .fov = 38, .creep = 0.04},
                          {.t = 2.09, .p = {0.28, 1.46, 5.40}, .look = vec3{0.0, 1.43, 4.5}, .fov = 35, .move = 1.90, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 12. rush
static std::shared_ptr<World> rushShot() {
  Kit k = kitchen(); auto w = k.w;
  Mat trimM = paint("#e7e0ce", .72), doorM = paint("#7c5b3f", .82), leafM = paint("#8a6848", .78);
  N dr = group(); w->add(dr);
  dr->add(bx({0.04, 2.14, 1.02}, {3.69, 1.07, 0.45}, paint("#070b0e", .95)));
  dr->add(bx({0.11, 2.24, 0.12}, {3.64, 1.12, -0.09}, trimM, {.r = .02}));
  dr->add(bx({0.11, 2.24, 0.12}, {3.64, 1.12, 0.99}, trimM, {.r = .02}));
  dr->add(bx({0.11, 0.12, 1.20}, {3.64, 2.21, 0.45}, trimM, {.r = .02}));
  N leaf = group(); leaf->pos = {3.65, 0, 0.98}; leaf->rot = euler(0, 1.02, 0); dr->add(leaf);
  leaf->add(bx({0.90, 2.04, 0.055}, {-0.45, 1.04, 0}, leafM, {.r = .02}));
  leaf->add(bx({0.08, 0.05, 0.08}, {-0.80, 1.02, 0.06}, paint("#d7b15c", .4), {.r = .02}));
  auto max = cast(*w, "max", {3.28, 0, 0.88});
  auto ivy = cast(*w, "ivy", {3.50, 0, 0.28});
  max->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed", .at = vec3{3.28, 0, 0.88}});
  max->key({.t = 0.06, .dur = 0.92, .ease = "linear", .face = "shock", .pose = "relaxed", .at = vec3{0.58, 0, -1.32}, .walk = 1});
  max->key({.t = 1.00, .dur = 0.22, .face = "spot", .pose = "relaxed", .gaze = vec2{0.22, -0.14}, .pitch = 0.12, .lean = 2});
  max->key({.t = 1.38, .dur = 0.22, .face = "suspicious", .pose = "think", .gaze = vec2{0.18, -0.18}, .pitch = 0.14, .tilt = -3});
  max->blink({1.15}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed", .at = vec3{3.50, 0, 0.28}});
  ivy->key({.t = 0.08, .dur = 0.94, .ease = "linear", .face = "shock", .pose = "relaxed", .at = vec3{-0.62, 0, -1.16}, .walk = 1});
  ivy->key({.t = 1.08, .dur = 0.22, .face = "spot", .pose = "relaxed", .gaze = vec2{0.25, -0.16}, .pitch = 0.12});
  ivy->key({.t = 1.42, .dur = 0.20, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.2, -0.12}, .yaw = -0.28, .tilt = 3});
  ivy->blink({1.2}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {1.05, 1.80, 3.85}, .look = vec3{3.15, 1.18, 0.50}, .fov = 58, .creep = 0.04},
                          {.t = 0.55, .p = {0.98, 1.76, 3.55}, .look = vec3{2.20, 1.22, 0.10}, .fov = 56, .move = 0.55, .ease = "soft"},
                          {.t = 1.08, .p = {0.86, 1.70, 3.25}, .look = vec3{0.02, 1.30, -1.22}, .fov = 55, .move = 0.70, .ease = "soft"},
                          {.t = 1.66, .p = {0.72, 1.62, 2.95}, .look = vec3{-0.05, 1.32, -1.42}, .fov = 52, .move = 0.58, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 13. cook (cup in, wait, press again)
static std::shared_ptr<World> cookShot() {
  Kit k = kitchen(); auto w = k.w;
  N dish = group();
  dish->add(cylN(0.16, 0.13, 0.02, {0, 0.011, 0}, paint("#f4f0e6", .4), 24));
  dish->add(burgerOnly());
  w->add(dish);
  w->tick([k, dish](double t, World&) {
    double u = sio(seg(t, 0.10, 0.52));
    dish->pos = {0.42 + (-0.425 - 0.42) * u, 1.15 + 0.27 * std::sin(u * PI) - 0.13 * u, -1.28 + (-2.18 + 1.28) * u};
    dish->visible = t < 0.57;
    k.door->rot = euler(0, -1.22 * (1.0 - sio(seg(t, 0.55, 1.03))), 0);
  });
  auto max = cast(*w, "max", {0.58, 0, -1.32});
  auto ivy = cast(*w, "ivy", {-0.62, 0, -1.16});
  max->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed", .gaze = vec2{0.2, -0.2}, .pitch = 0.15});
  max->key({.t = 0.85, .dur = 0.22, .face = "suspicious", .pose = "think", .gaze = vec2{0.2, -0.15}, .pitch = 0.14});
  max->key({.t = 1.70, .dur = 0.24, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.2, -0.2}, .yaw = 0.2, .pitch = 0.12, .tilt = -4});
  max->key({.t = 2.08, .dur = 0.18, .ease = "back", .face = "suspicious", .yaw = 0.12, .tilt = 3});
  max->key({.t = 2.52, .dur = 0.22, .face = "suspicious", .gaze = vec2{0.18, -0.14}, .yaw = 0.28, .pitch = 0.13, .tilt = 3, .lean = 2});
  max->key({.t = 2.96, .dur = 0.24, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.15, -0.1}, .yaw = 0.18, .tilt = -3});
  max->key({.t = 3.42, .dur = 0.22, .face = "tired", .pose = "shrug", .gaze = vec2{0.15, -0.05}, .yaw = 0.10, .tilt = 3});
  max->blink({0.6, 1.45, 2.3, 3.15}); max->press(2.64, {-0.115, 1.14, -1.89}, 0.16, 0.32, false); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.25, -0.2}, .pitch = 0.15});
  ivy->key({.t = 0.92, .dur = 0.24, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{0.25, -0.2}, .pitch = 0.14});
  ivy->key({.t = 1.72, .dur = 0.22, .face = "deadpan", .pose = "think", .gaze = vec2{0.15, -0.18}, .yaw = -0.24, .tilt = 4});
  ivy->key({.t = 2.12, .dur = 0.22, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.2, -0.18}, .yaw = 0.08, .tilt = 0});
  ivy->key({.t = 2.58, .dur = 0.22, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{0.18, -0.16}, .yaw = 0.0});
  ivy->key({.t = 3.06, .dur = 0.22, .face = "tired", .pose = "relaxed", .gaze = vec2{0.15, -0.06}, .yaw = -0.08, .tilt = -2});
  ivy->key({.t = 3.50, .dur = 0.20, .face = "suspicious", .pose = "shrug", .gaze = vec2{0.15, -0.04}, .yaw = -0.16, .tilt = 3});
  ivy->blink({0.55, 1.35, 2.25, 3.25}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {2.45, 1.45, 2.6}, .look = vec3{0.15, 1.28, -1.5}, .fov = 52, .creep = 0.04},
                          {.t = 1.75, .p = {2.10, 1.41, 2.30}, .look = vec3{0.12, 1.27, -1.55}, .fov = 51, .move = 1.70, .ease = "soft"},
                          {.t = 3.63, .p = {1.78, 1.36, 1.93}, .look = vec3{0.08, 1.24, -1.62}, .fov = 48, .move = 1.82, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 14. slew
static std::shared_ptr<World> slewShot() {
  Out o = outback({-2, 0, -4}, true, {8.5, 0, -7}, true); auto w = o.w;
  w->tick([o](double t, World&) {
    double yaw, pitch;
    if (t < 1.08) { yaw = 0.85 * std::sin(t * 2.8 + 0.3); pitch = 0.52 + 0.2 * std::sin(t * 3.4); }
    else {
      double u = sio(seg(t, 1.08, 1.72));
      double y0 = 0.85 * std::sin(1.08 * 2.8 + 0.3), p0 = 0.52 + 0.2 * std::sin(1.08 * 3.4);
      yaw = y0 + (-0.95 - y0) * u; pitch = p0 + (0.4 - p0) * u;
    }
    o.dishAz->rot = euler(0, yaw, 0);
    o.dishEl->rot = euler(pitch, 0, 0);
  });
  w->camera = cameraPath({{.t = 0, .p = {8.8, 2.6, 18.5}, .look = vec3{-2.5, 6.2, -4.5}, .fov = 56, .creep = 0.04},
                          {.t = 2.06, .p = {3.6, 3.35, 21.7}, .look = vec3{1.7, 5.2, -4.5}, .fov = 56, .move = 2.0, .creep = 0.03, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 15. sneaker (Leo first appearance)
static std::shared_ptr<World> sneakerShot() {
  Kit k = kitchen(); auto w = k.w;
  w->tick([k](double t, World&) { k.timer03->visible = std::fmod(t, 0.5) < 0.34; });
  burgerOnCounter(*w, {0.95, 0.955, -1.93}, true);
  auto leo = cast(*w, "leo", {1.78, 0, -0.18});
  leo->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .at = vec3{1.78, 0, -0.18}});
  leo->key({.t = 0.50, .dur = 0.02, .face = "happy", .at = vec3{1.78, 0, -0.18}});
  leo->key({.t = 0.55, .dur = 1.08, .ease = "linear", .face = "smug", .pose = "relaxed", .gaze = vec2{0.15, -0.2}, .pitch = 0.1, .at = vec3{0.24, 0, -1.36}, .walk = 1});
  leo->key({.t = 1.78, .dur = 0.20, .face = "smug", .pose = "relaxed", .gaze = vec2{-0.18, -0.22}, .pitch = 0.18, .tilt = -4});
  leo->key({.t = 2.20, .dur = 0.16, .face = "grin", .gaze = vec2{-0.22, -0.22}, .pitch = 0.14, .tilt = 2, .lean = 3});
  leo->key({.t = 2.68, .dur = 0.22, .face = "smug", .gaze = vec2{-0.1, -0.12}, .pitch = 0.04, .tilt = -3});
  leo->key({.t = 3.28, .dur = 0.26, .face = "smug", .pose = "point", .gaze = vec2{0.05, -0.15}, .tilt = 4, .lean = 2, .handR = vec2{96, -46}});
  leo->key({.t = 3.88, .dur = 0.28, .face = "grin", .pose = "relaxed", .gaze = vec2{0.08, -0.18}, .pitch = 0.08, .tilt = -3});
  leo->key({.t = 4.35, .dur = 0.28, .face = "smug", .pose = "relaxed", .gaze = vec2{0.02, -0.16}, .pitch = 0.06, .tilt = 2});
  leo->blink({1.2, 2.0, 2.8, 3.7, 4.4});
  leo->press(2.72, {-0.115, 1.14, -1.885}, 0.20, 0.30, true);
  leo->press(3.58, {-0.115, 1.14, -1.885}, 0.18, 0.28, true);
  leo->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-2.55, 1.65, 2.95}, .look = vec3{0.65, 1.34, -1.05}, .fov = 55, .creep = 0.04},
                          {.t = 1.65, .p = {-2.15, 1.55, 2.45}, .look = vec3{0.35, 1.32, -1.38}, .fov = 53, .move = 1.60, .ease = "soft"},
                          {.t = 4.77, .p = {-0.82, 1.40, 1.48}, .look = vec3{0.02, 1.20, -1.86}, .fov = 47, .move = 3.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 16. POV door open
static std::shared_ptr<World> doorPovShot() {
  Kit k = kitchen(); auto w = k.w;
  Tex t02 = texTimer("0:02");
  N timer02 = decal(t02, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  timer02->visible = false; w->add(timer02);
  // leaking wave ring (one thin ring)
  addWave(*w, {-0.38, 1.16, -1.84}, {-0.20, 1.62, -1.62}, 0.55, 1.75, 1, 0.06, 0.20, 0.05, "#a9efff");
  auto leo = cast(*w, "leo", {0.18, 0, -1.36});
  leo->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = 2.98, .pitch = 0.06, .tilt = -2});
  leo->key({.t = 0.26, .dur = 0.16, .face = "suspicious", .yaw = 2.92, .pitch = 0.08, .tilt = 1, .lean = 1});
  leo->key({.t = 0.58, .dur = 0.16, .ease = "back", .face = "happy", .yaw = 2.84, .pitch = 0.02, .tilt = -4, .lean = -2, .pop = 1});
  leo->key({.t = 0.90, .dur = 0.20, .face = "grin", .pose = "relaxed", .yaw = 2.76, .pitch = 0.06, .tilt = 3, .lean = 0, .pop = 1});
  leo->key({.t = 1.32, .dur = 0.22, .face = "suspicious", .yaw = 2.58, .pitch = 0.1, .tilt = 3, .lean = -1});
  leo->key({.t = 1.72, .dur = 0.26, .face = "surprised", .yaw = 2.48, .pitch = 0.08, .tilt = -2});
  leo->press(0.16, {-0.10, 1.235, -1.885}, 0.08, 0.14, true);
  leo->press(0.34, {-0.19, 1.16, -1.84}, 0.05, 0.12, true);
  leo->press(0.50, {-0.218, 1.16, -1.69}, 0.05, 0.12, true);
  leo->press(0.76, {-0.36, 1.16, -1.57}, 0.05, 0.13, true);
  leo->press(0.98, {-0.60, 1.16, -1.40}, 0.09, 0.13, true);
  leo->blink({0.8, 1.65});
  leo->live(*w);
  w->tick([k, timer02](double t, World&) {
    k.timer03->visible = (t < 0.30);
    timer02->visible = (t >= 0.30);
    double ang = -1.3 * sio(seg(t, 0.32, 1.08));
    k.door->rot = euler(0, ang, 0);
  });
  w->camera = cameraPath({{.t = 0, .p = {-0.42, 1.50, 0.74}, .look = vec3{-0.05, 1.27, -1.88}, .fov = 43, .creep = 0.03},
                          {.t = 2.12, .p = {-0.28, 1.46, 0.34}, .look = vec3{-0.08, 1.23, -1.88}, .fov = 39, .move = 1.95, .creep = 0.03, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 17. scream
static std::shared_ptr<World> screamShot() {
  Out o = outback({0, 0, 0}, false); auto w = o.w;
  vec3 feed{0, 12.05, 4.36};
  w->tick([o](double t, World& W) {
    double env = sio(seg(t, 1.40, 1.58)) * (1.0 - sio(seg(t, 1.90, 2.42)));
    o.dishEl->rot = euler(0.62 + 0.035 * env * std::sin(t * 44), 0, 0);
    o.dishAz->rot = euler(0, 0.03 * env * std::sin(t * 35 + 1), 0);
    if (t > 1.55 && t < 1.78) W.flash = std::max(W.flash, 0.10 * std::exp(-std::pow((t - 1.63) / 0.035, 2)));
  });
  auto star = std::make_shared<Star>(12, true, "#c8f8ff"); w->add(star->node);
  auto star2 = std::make_shared<Star>(8, true, "#ffe9c2"); w->add(star2->node);
  w->lateTick([star, star2, feed](double t, const World& W) {
    double k = 1.1 * std::exp(-std::pow((t - 1.63) / 0.075, 2)) + 0.55 * std::exp(-std::pow((t - 2.12) / 0.10, 2));
    star->show(sat(k), feed, 1.25, W, t * 1.1);
    star2->show(sat(0.45 * k), vec3{-0.2, 15.8, 3.0}, 0.95, W, t * 0.7);
  });
  addWave(*w, feed, {-3.0, 16.5, -1.0}, 1.55, 2.40, 1, 0.12, 0.5, 0.35, "#aef2ff");
  auto max = cast(*w, "max", {2.0, 0, 10.0});
  auto ivy = cast(*w, "ivy", {2.9, 0, 9.7});
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.1, 0.6}});
  max->key({.t = 1.42, .dur = 0.12, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.15, 0.5}, .pitch = -0.1, .pop = 1});
  max->key({.t = 1.68, .dur = 0.14, .ease = "back", .face = "terror", .pose = "armsUp", .gaze = vec2{0.15, 0.35}, .tilt = -4, .lean = -5, .shake = 0.5, .pop = 1});
  max->key({.t = 2.06, .dur = 0.18, .face = "terror", .pose = "armsUp", .tilt = 4, .lean = -6, .shake = 0.65, .pop = 0.5});
  max->key({.t = 2.30, .dur = 0.16, .face = "panic", .pose = "armsUp", .tilt = -5, .lean = -5, .shake = 0.5});
  max->blink({1.30}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.1, 0.6}});
  ivy->key({.t = 1.46, .dur = 0.12, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.1, 0.5}, .pitch = -0.1, .pop = 1});
  ivy->key({.t = 1.72, .dur = 0.14, .ease = "back", .face = "terror", .pose = "armsUp", .gaze = vec2{-0.1, 0.35}, .tilt = 4, .lean = -5, .shake = 0.5, .pop = 1});
  ivy->key({.t = 2.10, .dur = 0.18, .face = "terror", .pose = "armsUp", .tilt = -3, .lean = -6, .shake = 0.65, .pop = 0.5});
  ivy->key({.t = 2.32, .dur = 0.16, .face = "panic", .pose = "armsUp", .tilt = 5, .lean = -5, .shake = 0.5});
  ivy->blink({1.32}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {7.8, 2.2, 17.5}, .look = vec3{0.6, 6.8, 0.0}, .fov = 56, .creep = 0.04},
                          {.t = 0.95, .p = {6.8, 2.4, 16.2}, .look = vec3{0.55, 6.0, 1.0}, .fov = 54, .move = 0.9, .ease = "soft"},
                          {.t = 1.65, .p = {6.30, 2.50, 15.8}, .look = vec3{1.20, 4.20, 4.0}, .fov = 58, .move = 0.70, .ease = "soft"},
                          {.t = 2.20, .p = {4.35, 1.75, 14.5}, .look = vec3{2.45, 1.55, 9.9}, .fov = 45, .move = 0.56, .ease = "soft"},
                          {.t = 2.48, .p = {4.15, 1.65, 14.4}, .look = vec3{2.45, 1.55, 9.9}, .fov = 44, .move = 0.30, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 18. culprit (close on employee)
static std::shared_ptr<World> culpritShot() {
  Kit k = kitchen(); auto w = k.w;
  k.door->rot = euler(0, -1.3, 0);
  w->tick([k](double t, World&) { k.timer03->visible = std::fmod(t, 0.5) < 0.34; });
  vec3 pB{0.52, 1.08, -0.68};
  N bh = burgerOnly(); bh->pos = pB; bh->scl = {0.95, 0.95, 0.95}; w->add(bh);
  auto leo = cast(*w, "leo", {0.82, 0, -0.95});
  leo->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .gaze = vec2{0.1, 0.05}, .gripR = pB});
  leo->key({.t = 1.15, .dur = 0.14, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.15, 0.1}, .yaw = -0.22, .tilt = -4, .gripR = pB, .pop = 1});
  leo->key({.t = 1.65, .dur = 0.26, .face = "nervous", .gaze = vec2{-0.25, 0.05}, .yaw = -0.28, .tilt = 3, .sweat = 1, .shake = 0.4, .gripR = pB});
  leo->key({.t = 2.42, .dur = 0.26, .face = "grin", .gaze = vec2{-0.15, 0.0}, .yaw = -0.18, .tilt = 5, .lean = -2, .sweat = 0.8, .shake = 0.2, .gripR = pB, .pop = 1});
  leo->key({.t = 3.18, .dur = 0.26, .face = "nervous", .gaze = vec2{-0.18, 0.02}, .yaw = -0.22, .tilt = -3, .sweat = 0.6, .shake = 0.2, .gripR = pB});
  leo->key({.t = 3.62, .dur = 0.26, .face = "smug", .gaze = vec2{-0.1, 0.0}, .yaw = -0.12, .tilt = 3, .sweat = 0.45, .shake = 0.0, .gripR = pB});
  leo->blink({0.55, 1.5, 2.8}); leo->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.60, 1.48, 4.0}, .look = vec3{0.78, 1.45, -0.9}, .fov = 45, .creep = 0.04},
                          {.t = 1.95, .p = {0.64, 1.46, 3.72}, .look = vec3{0.78, 1.44, -0.9}, .fov = 43, .move = 1.85, .ease = "soft"},
                          {.t = 4.03, .p = {0.72, 1.42, 3.22}, .look = vec3{0.80, 1.41, -0.9}, .fov = 41, .move = 2.0, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 19. leak close insert
static std::shared_ptr<World> leakShot() {
  Kit k = kitchen(); auto w = k.w;
  openDoor(*w, k.door, 0.35, 0.50, -1.2);
  Tex t02 = texTimer("0:02"), t01 = texTimer("0:01"), t00 = texTimer("0:00");
  N timer02 = decal(t02, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  N timer01 = decal(t01, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  N timer00 = decal(t00, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  w->add(timer02); w->add(timer01); w->add(timer00);
  w->tick([k, timer02, timer01, timer00](double t, World&) {
    k.timer03->visible = false;
    timer02->visible = (t < 1.35);
    timer01->visible = (t >= 1.35 && t < 2.65);
    timer00->visible = (t >= 2.65);
  });
  addWave(*w, {-0.35, 1.16, -1.86}, {-0.18, 1.42, -1.55}, 1.35, 3.10, 1, 0.06, 0.16, 0.08, "#a9efff");
  auto star = std::make_shared<Star>(6, true, "#bff4ff"); w->add(star->node);
  w->lateTick([star](double t, const World& W) {
    double k = 0.32 + 0.08 * std::sin(t * 5.0) + 0.30 * std::exp(-std::pow((t - 1.55) / 0.10, 2));
    star->show(sat(k), vec3{-0.42, 1.16, -1.80}, 0.36, W, t * 0.8);
  });
  w->camera = cameraPath({{.t = 0, .p = {0.62, 1.32, -0.52}, .look = vec3{-0.25, 1.18, -1.9}, .fov = 46, .creep = 0.04},
                          {.t = 1.10, .p = {0.52, 1.30, -0.64}, .look = vec3{-0.27, 1.18, -1.9}, .fov = 44, .move = 1.05, .ease = "soft"},
                          {.t = 3.92, .p = {0.32, 1.25, -0.86}, .look = vec3{-0.32, 1.16, -1.9}, .fov = 40, .move = 2.85, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 20. space (wide low angle, ring arrives)
static std::shared_ptr<World> spaceShot() {
  Out o = outback({-3.0, 0, -15}, true, {4.6, 0, 4}, true); auto w = o.w;
  vec3 window{6.15, 1.9, 5.95};
  vec3 feed{-3.0, 11.8, -10.7};
  addWave(*w, window, feed, 0.1, 1.45, 1, 0.12, 0.55, 2.0, "#a9efff");
  auto star = std::make_shared<Star>(12, true, "#c8f8ff"); w->add(star->node);
  w->lateTick([star, feed](double t, const World& W) {
    double k = 1.0 * std::exp(-std::pow((t - 1.42) / 0.10, 2)) + 0.5 * std::exp(-std::pow((t - 1.85) / 0.14, 2));
    star->show(sat(k), feed, 1.2, W, t * 0.8);
  });
  w->tick([o](double t, World& W) {
    double u = sio(seg(t, 1.35, 1.6));
    o.dishEl->rot = euler(0.62 + 0.025 * u + 0.008 * std::sin(t * 9.0) * u, 0, 0);
    if (t > 1.35 && t < 1.6) W.flash = std::max(W.flash, 0.12 * std::exp(-std::pow((t - 1.45) / 0.05, 2)));
  });
  w->camera = cameraPath({{.t = 0, .p = {1.8, 1.9, 25.0}, .look = vec3{0.2, 6.6, -5.0}, .fov = 56, .creep = 0.04},
                          {.t = 3.10, .p = {1.10, 2.72, 23.0}, .look = vec3{0.2, 6.6, -5.0}, .fov = 56, .move = 2.8, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 21a. years papers
static std::shared_ptr<World> papersShot() {
  Ctrl c = controlRoom(); auto w = c.w; c.years->visible = true;
  Mat paper = paint("#f4efdf", .9);
  std::vector<N> sheets;
  for (int i = 0; i < 7; i++) { N p = bx({0.3, 0.004, 0.21}, {-1.2 + i * 0.28, 2.5, -0.7 + (i % 3) * 0.3}, paper, {.cast = false}); p->dynamic = true; w->add(p); sheets.push_back(p); }
  w->tick([sheets](double t, World&) {
    for (size_t i = 0; i < sheets.size(); i++) {
      double ph = i * 0.143;
      double u = std::fmod(t * (0.45 + 0.07 * (i % 3)) + ph, 1.0);
      sheets[i]->pos = {-1.35 + i * 0.28 + 0.16 * std::sin(t * 4.3 + i), 2.85 - 2.65 * u, -0.3 - (i % 3) * 0.35 + 0.1 * std::sin(t * 3.7 + i * 2)};
      sheets[i]->rot = euler(0.5 * std::sin(t * 5.6 + i * 1.3), 0.7 * std::sin(t * 4.1 + i * 2.1), 1.6 * t * (i % 2 ? 1 : -1));
    }
  });
  auto max = cast(*w, "max", {-0.5, 0, -0.85});
  auto ivy = cast(*w, "ivy", {0.5, 0, -0.78});
  max->key({.t = 0, .dur = 0, .face = "tired", .pose = "slump", .gaze = vec2{0.1, 0.55}, .tilt = -3});
  max->key({.t = 0.45, .dur = 0.25, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.05, 0.3}, .pitch = -0.1, .tilt = 2});
  max->key({.t = 0.8, .dur = 0.25, .face = "suspicious", .pose = "think", .gaze = vec2{0.2, 0.25}, .pitch = -0.05});
  max->blink({0.5}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "tired", .pose = "think", .gaze = vec2{0.1, 0.45}, .tilt = 3});
  ivy->key({.t = 0.5, .dur = 0.25, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.0, 0.25}, .pitch = -0.05, .tilt = -2});
  ivy->key({.t = 0.85, .dur = 0.22, .face = "suspicious", .pose = "shrug", .gaze = vec2{0.15, 0.2}, .yaw = -0.2, .pitch = 0.0});
  ivy->blink({0.55}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {2.15, 1.52, 3.15}, .look = vec3{0.1, 1.48, -1.25}, .fov = 56, .creep = 0.06},
                          {.t = 1.1, .p = {1.72, 1.49, 2.78}, .look = vec3{0.05, 1.45, -1.25}, .fov = 56, .move = 1.0, .creep = 0.06, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 21b. years screens
static std::shared_ptr<World> screensShot() {
  Ctrl c = controlRoom(); auto w = c.w; c.years->visible = true;
  auto max = cast(*w, "max", {-0.44, 0, -1.02});
  auto ivy = cast(*w, "ivy", {0.48, 0, -0.98});
  max->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{0.1, 0.6}, .pitch = -0.12});
  max->key({.t = 0.32, .dur = 0.25, .face = "surprised", .pose = "point", .gaze = vec2{0.12, 0.55}, .pitch = -0.1, .handR = vec2{106, -36}});
  max->key({.t = 0.75, .dur = 0.25, .face = "suspicious", .pose = "point", .gaze = vec2{0.1, 0.5}, .pitch = -0.08, .handR = vec2{102, -36}});
  max->blink({0.55}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "tired", .pose = "think", .gaze = vec2{0.05, 0.55}, .pitch = -0.1});
  ivy->key({.t = 0.38, .dur = 0.25, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{0.15, 0.5}, .pitch = -0.08, .tilt = 3});
  ivy->key({.t = 0.8, .dur = 0.25, .face = "surprised", .pose = "relaxed", .gaze = vec2{0.1, 0.45}, .pitch = -0.06, .tilt = 0});
  ivy->blink({0.6}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.80, 1.75, 2.88}, .look = vec3{-0.15, 2.02, -2.5}, .fov = 46, .creep = 0.04},
                          {.t = 1.15, .p = {0.64, 1.70, 2.52}, .look = vec3{-0.15, 2.02, -2.5}, .fov = 45, .move = 1.0, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 21c. theories board
static std::shared_ptr<World> theoriesShot() {
  Ctrl c = controlRoom(); auto w = c.w;
  auto max = cast(*w, "max", {-2.08, 0, -1.5});
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "point", .gaze = vec2{-0.2, 0.4}, .yaw = -0.5, .pitch = 0.05, .handR = vec2{116, -30}});
  max->key({.t = 0.45, .dur = 0.25, .face = "surprised", .pose = "point", .gaze = vec2{-0.25, 0.45}, .yaw = -0.55, .pitch = 0.0, .tilt = -4, .handR = vec2{120, -42}});
  max->key({.t = 0.82, .dur = 0.22, .face = "suspicious", .pose = "point", .gaze = vec2{-0.2, 0.35}, .yaw = -0.45, .handR = vec2{108, -28}});
  max->blink({0.5}); max->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-0.15, 2.08, 2.75}, .look = vec3{-2.55, 2.0, -2.55}, .fov = 44, .creep = 0.04},
                          {.t = 1.08, .p = {-0.42, 2.02, 2.35}, .look = vec3{-2.55, 2.0, -2.55}, .fov = 43, .move = 0.98, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 22. waiting
static std::shared_ptr<World> waitingShot() {
  Kit k = kitchen(); auto w = k.w;
  w->tick([k](double t, World&) { k.timer03->visible = std::fmod(t, 0.48) < 0.32; });
  burgerOnCounter(*w, {0.95, 0.955, -1.93}, true);
  auto leo = cast(*w, "leo", {0.22, 0, -1.36});
  leo->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.15, -0.24}, .pitch = 0.16, .tilt = -4});
  leo->key({.t = 0.38, .dur = 0.2, .face = "nervous", .pose = "relaxed", .gaze = vec2{0.15, -0.25}, .yaw = 0.25, .pitch = 0.18, .tilt = 3, .shake = 0.25});
  leo->key({.t = 0.85, .dur = 0.22, .face = "smug", .pose = "point", .gaze = vec2{0.15, -0.22}, .pitch = 0.15, .tilt = -3, .handR = vec2{96, -44}});
  leo->key({.t = 1.2, .dur = 0.22, .face = "suspicious", .pose = "point", .gaze = vec2{0.1, -0.2}, .pitch = 0.14, .shake = 0.5, .handR = vec2{100, -48}});
  leo->blink({0.5, 1.1}); leo->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-1.95, 1.44, 2.1}, .look = vec3{0.15, 1.3, -1.8}, .fov = 52, .creep = 0.05},
                          {.t = 1.66, .p = {-1.57, 1.41, 1.71}, .look = vec3{0.12, 1.28, -1.8}, .fov = 51, .move = 1.38, .creep = 0.05, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 23a. timer insert
static std::shared_ptr<World> timerInsertShot() {
  Kit k = kitchen(); auto w = k.w;
  Tex t02 = texTimer("0:02");
  N timer02 = decal(t02, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  timer02->visible = false; w->add(timer02);
  auto leo = cast(*w, "leo", {0.18, 0, -1.36});
  leo->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = 2.96, .pitch = 0.06, .tilt = -2, .lean = -1});
  leo->key({.t = 0.34, .dur = 0.14, .face = "deadpan", .yaw = 2.92, .pitch = 0.09, .tilt = 2, .lean = 3});
  leo->key({.t = 0.58, .dur = 0.20, .face = "smug", .yaw = 2.86, .pitch = 0.04, .tilt = 3, .lean = 1, .pop = 0.6});
  leo->press(0.36, {-0.10, 1.235, -1.885}, 0.14, 0.20, true);
  leo->blink({0.62});
  leo->live(*w);
  w->tick([k, timer02](double t, World&) {
    k.timer03->visible = t < 0.36; timer02->visible = t >= 0.36;
  });
  w->camera = cameraPath({{.t = 0, .p = {-0.42, 1.50, 0.62}, .look = vec3{-0.04, 1.26, -1.88}, .fov = 39, .creep = 0.03},
                          {.t = 0.92, .p = {-0.33, 1.48, 0.34}, .look = vec3{-0.06, 1.25, -1.88}, .fov = 37, .move = 0.87, .creep = 0.03, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 23b. door opens
static std::shared_ptr<World> doorOpenShot() {
  Kit k = kitchen(); auto w = k.w;
  Tex t02 = texTimer("0:02");
  N timer02 = decal(t02, 0.115, 0.05, {-0.115, 1.32, -1.894}, DecalOpt{.emit = 1.6});
  timer02->visible = false; w->add(timer02);
  addWave(*w, {-0.38, 1.16, -1.84}, {-0.20, 1.62, -1.62}, 0.58, 1.25, 1, 0.06, 0.20, 0.05, "#a9efff");
  auto leo = cast(*w, "leo", {0.18, 0, -1.36});
  leo->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = 2.96, .pitch = 0.06, .tilt = -2});
  leo->key({.t = 0.30, .dur = 0.18, .face = "suspicious", .yaw = 2.90, .pitch = 0.08, .tilt = 2, .lean = 3});
  leo->key({.t = 0.62, .dur = 0.16, .face = "happy", .yaw = 2.82, .pitch = 0.04, .tilt = -3, .lean = 2, .pop = 1});
  leo->key({.t = 0.98, .dur = 0.24, .face = "grin", .pose = "relaxed", .yaw = 2.74, .pitch = 0.08, .tilt = 3, .lean = 0, .pop = 2});
  leo->press(0.18, {-0.19, 1.16, -1.84}, 0.08, 0.24, true);
  leo->press(0.44, {-0.218, 1.16, -1.690}, 0.06, 0.12, true);
  leo->press(0.80, {-0.566, 1.16, -1.432}, 0.10, 0.16, true);
  leo->blink({0.5, 1.05});
  leo->live(*w);
  w->tick([k, timer02](double t, World&) {
    k.timer03->visible = false;
    timer02->visible = true;
    double ang = -1.3 * sio(seg(t, 0.20, 0.76));
    k.door->rot = euler(0, ang, 0);
  });
  w->camera = cameraPath({{.t = 0, .p = {-0.42, 1.50, 0.66}, .look = vec3{-0.06, 1.25, -1.88}, .fov = 41, .creep = 0.03},
                          {.t = 1.3, .p = {-0.30, 1.47, 0.32}, .look = vec3{-0.10, 1.22, -1.88}, .fov = 39, .move = 1.15, .creep = 0.03, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 23c. close scream
static std::shared_ptr<World> screamCloseShot() {
  Kit k = kitchen(); auto w = k.w;
  k.door->rot = euler(0, -1.3, 0);
  w->tick([k](double t, World&) { k.timer03->visible = std::fmod(t, 0.4) < 0.28; });
  auto max = cast(*w, "max", {-0.22, 0, -1.05});
  auto ivy = cast(*w, "ivy", {0.24, 0, -1.0});
  max->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.2, -0.1}, .pitch = 0.1});
  max->key({.t = 0.16, .dur = 0.12, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.15, -0.05}, .pitch = 0.0, .tilt = -4, .pop = 1});
  max->key({.t = 0.34, .dur = 0.12, .ease = "back", .face = "terror", .pose = "armsUp", .gaze = vec2{0.1, 0.05}, .tilt = 4, .lean = -6, .shake = 0.5, .pop = 1});
  max->key({.t = 0.72, .dur = 0.16, .face = "terror", .pose = "armsUp", .tilt = -4, .lean = -5, .shake = 0.65, .pop = 0.4});
  max->blink({0.1}); max->live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.2, -0.1}, .pitch = 0.1});
  ivy->key({.t = 0.18, .dur = 0.12, .ease = "back", .face = "surprised", .pose = "relaxed", .gaze = vec2{0.15, -0.05}, .pitch = 0.0, .tilt = 4, .pop = 1});
  ivy->key({.t = 0.36, .dur = 0.12, .ease = "back", .face = "terror", .pose = "armsUp", .gaze = vec2{0.1, 0.05}, .tilt = -4, .lean = -6, .shake = 0.5, .pop = 1});
  ivy->key({.t = 0.74, .dur = 0.16, .face = "terror", .pose = "armsUp", .tilt = 4, .lean = -5, .shake = 0.65, .pop = 0.4});
  ivy->blink({0.12}); ivy->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.10, 1.54, 2.15}, .look = vec3{0.02, 1.55, -1.25}, .fov = 50, .creep = 0.04},
                          {.t = 0.82, .p = {0.08, 1.52, 1.93}, .look = vec3{0.02, 1.55, -1.25}, .fov = 49, .move = 0.72, .creep = 0.04, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ 24. loop (matches shot 1 first frame)
static std::shared_ptr<World> loopShot() {
  Out o = outback({0, 0, 0}, false); auto w = o.w;
  vec3 feed{0, 12.05, 4.36};
  auto star = std::make_shared<Star>(12, true, "#c8f8ff"); w->add(star->node);
  w->lateTick([star, feed](double t, const World& W) {
    double k = 0.75 * std::exp(-std::pow((t - 0.12) / 0.06, 2)) + 0.4 * std::exp(-std::pow((t - 0.21) / 0.06, 2));
    star->show(sat(k), feed, 1.05, W, t * 0.9);
  });
  w->lamps.push_back({feed, hex("#9fe9ff"), 2.4, 10});
  w->camera = cameraPath({{.t = 0, .p = {8.6, 1.9, 20.6}, .look = vec3{0.0, 6.9, 0.0}, .fov = 58},
                          {.t = 0.25, .p = {8.58, 1.92, 20.5}, .look = vec3{0.0, 6.9, 0.0}, .fov = 58, .move = 0.25}});
  return w;
}

}  // namespace

RK_SCENE(parkes) {
  Film f = joinShots({
    {"hook", 2.70, hookShot},
    {"seventeen", 3.15, seventeenShot},
    {"listen", 3.00, listenShot},
    {"blip", 1.60, blipShot},
    {"screen", 2.55, screenShot},
    {"calendar", 2.25, calendarShot},
    {"highfive", 1.95, highfiveShot},
    {"lightning", 2.80, lightningShot},
    {"focus", 3.60, focusShot},
    {"monitor", 3.71, monitorShot},
    {"freq", 2.09, freqShot},
    {"rush", 1.66, rushShot},
    {"cook", 3.63, cookShot},
    {"slew", 2.06, slewShot},
    {"sneaker", 4.77, sneakerShot},
    {"doorpov", 2.12, doorPovShot},
    {"scream", 2.48, screamShot},
    {"culprit", 4.03, culpritShot},
    {"leak", 3.92, leakShot},
    {"space", 3.10, spaceShot},
    {"papers", 1.10, papersShot},
    {"screens", 1.15, screensShot},
    {"theories", 1.08, theoriesShot},
    {"waiting", 1.66, waitingShot},
    {"timer", 0.92, timerInsertShot},
    {"dooropen", 1.30, doorOpenShot},
    {"screamclose", 0.82, screamCloseShot},
    {"loop", 0.25, loopShot},
  });
  return f;
}
