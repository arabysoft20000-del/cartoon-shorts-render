#include "kit.h"
using namespace rk;

namespace {

using W = std::shared_ptr<World>;

// Exact shot lengths derived from films/barbados_timestamps.txt (149 words, 0.00-48.62; voice 48.68 s).
constexpr double D_s1 = 1.560, D_s2 = 1.460, D_s3 = 1.620, D_s4 = 2.100;
constexpr double D_s5 = 1.260, D_s6 = 1.760, D_s7 = 1.720, D_s8 = 1.540;
constexpr double D_s9 = 1.160, D_s10 = 2.580, D_s11 = 1.480, D_s12 = 1.960;
constexpr double D_s13 = 1.480, D_s14 = 1.620, D_s15 = 2.120, D_s16 = 1.720;
constexpr double D_s17 = 1.840, D_s18 = 1.620, D_s19 = 1.660, D_s20 = 2.500;
constexpr double D_s21 = 2.080, D_s22 = 1.880, D_s23 = 1.620, D_s24 = 1.860;
constexpr double D_s25 = 1.960, D_s26 = 1.620, D_s27 = 2.900;
constexpr double TAU = 2.0 * PI;

// The pitch: Barbados defends the goal at x = -20, Grenada the goal at x = +20.
constexpr double GOAL_L = -20.0, GOAL_R = 20.0;

void filled(Canvas& c, const std::function<void()>& path, Paint fill, Paint stroke = Paint("transparent"), double lw = 0) {
  c.beginPath();
  path();
  c.closePath();
  c.fillStyle(fill);
  c.fill();
  if (lw > 0) {
    c.strokeStyle(stroke);
    c.lineWidth(lw);
    c.lineJoin("round");
    c.lineCap("round");
    c.stroke();
  }
}

void text(Canvas& c, const std::string& s, double x, double y, double size, const std::string& col, const std::string& font = "BarlowCondensed-ExtraBold", const std::string& align = "center") {
  c.font(font, size);
  c.textAlign(align);
  c.textBaseline("middle");
  c.fillStyle(col);
  c.fillText(s, x, y);
}

double flashAt(double t, double f) {
  static const double left[] = {1, 0.62, 0.34, 0.15, 0.05};
  int n = (int)std::floor((t - f) * 30 + 1e-6);
  return t < f || n > 4 ? 0 : left[n];
}

double track(const std::vector<std::pair<double, double>>& k, double t) {
  if (t <= k.front().first) return k.front().second;
  for (size_t i = 1; i < k.size(); i++) if (t < k[i].first) return lerp(k[i - 1].second, k[i].second, smoothstep(k[i - 1].first, k[i].first, t));
  return k.back().second;
}

// ---------------------------------------------------------------- textures

Tex scoreboardTex(const std::string& hs, const std::string& as, bool qual = false) {
  return tex(1024, qual ? 460 : 380, [hs, as, qual](Canvas& c) {
    const double H = qual ? 460 : 380;
    c.fillStyle("#0d1120");
    c.fillRect(0, 0, 1024, H);
    c.strokeStyle("#2a3350");
    c.lineWidth(10);
    c.strokeRect(10, 10, 1004, H - 20);
    // team chips
    c.fillStyle("#1f57c3");
    c.fillRect(40, 44, 150, 96);
    c.fillStyle("#f7c948");
    c.fillRect(40, 140, 150, 18);
    c.fillStyle("#cf1f2e");
    c.fillRect(834, 44, 150, 96);
    c.fillStyle("#1e9e4f");
    c.fillRect(834, 140, 150, 18);
    text(c, "BAR", 115, 92, 58, "#f7c948", "ArchivoBlack-Regular");
    text(c, "GRE", 909, 92, 58, "#7be3a5", "ArchivoBlack-Regular");
    // big score
    c.shadow(Rgba("#9fd8ff"), 26);
    text(c, hs + "  -  " + as, 512, 118, 168, "#eaf6ff", "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
    text(c, "CARIBBEAN CUP 1994", 512, 232, 44, "#8fa4d8", "BarlowCondensed-ExtraBold");
    if (qual) {
      c.fillStyle("#0e7a35");
      c.fillRect(40, 292, 944, 128);
      c.strokeStyle("#7be3a5");
      c.lineWidth(6);
      c.strokeRect(52, 304, 920, 104);
      c.shadow(Rgba("#7be3a5"), 22);
      text(c, "QUALIFIED", 512, 356, 92, "#d9ffe6", "ArchivoBlack-Regular");
      c.shadow(Rgba(0, 0, 0, 0), 0);
    }
  });
}

Tex clockTex(const std::string& big, const std::string& small) {
  return tex(512, 400, [big, small](Canvas& c) {
    c.fillStyle("#0d1120");
    c.fillRect(0, 0, 512, 400);
    c.strokeStyle("#2a3350");
    c.lineWidth(10);
    c.strokeRect(10, 10, 492, 380);
    // tick ring
    c.strokeStyle("#3d4a72");
    c.lineWidth(4);
    for (int i = 0; i < 12; i++) {
      double a = i * TAU / 12;
      c.beginPath();
      c.moveTo(256 + std::cos(a) * 150, 170 + std::sin(a) * 150);
      c.lineTo(256 + std::cos(a) * 168, 170 + std::sin(a) * 168);
      c.stroke();
    }
    c.shadow(Rgba("#9fd8ff"), 24);
    text(c, big, 256, 170, 168, "#eaf6ff", "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
    text(c, small, 256, 320, 56, "#f7c948", "BarlowCondensed-ExtraBold");
  });
}

Tex netTex() {
  return tex(256, 256, [](Canvas& c) {
    c.strokeStyle("rgba(235,240,250,.55)");
    c.lineWidth(2.5);
    for (int i = 0; i <= 8; i++) {
      double u = i * 32;
      c.beginPath(); c.moveTo(u, 0); c.lineTo(u, 256); c.stroke();
      c.beginPath(); c.moveTo(0, u); c.lineTo(256, u); c.stroke();
    }
  }, true);
}

Tex ballTex() {
  return tex(256, 256, [](Canvas& c) {
    c.fillStyle("#f2efe6");
    c.fillRect(0, 0, 256, 256);
    c.fillStyle("#20242e");
    const double px[] = {64, 192, 128, 40, 216, 128};
    const double py[] = {64, 64, 128, 192, 192, 32};
    for (int i = 0; i < 6; i++) {
      c.beginPath();
      for (int k = 0; k < 5; k++) {
        double a = k * TAU / 5 - 1.2;
        double x = px[i] + std::cos(a) * 26, y = py[i] + std::sin(a) * 26;
        k ? c.lineTo(x, y) : c.moveTo(x, y);
      }
      c.closePath();
      c.fill();
    }
  }, true);
}

Tex adTex(const std::string& a, const std::string& b, const std::string& bg, const std::string& fg) {
  return tex(640, 128, [a, b, bg, fg](Canvas& c) {
    c.fillStyle(bg);
    c.fillRect(0, 0, 640, 128);
    c.strokeStyle(fg);
    c.lineWidth(5);
    c.strokeRect(8, 8, 624, 112);
    text(c, a, 320, 52, 52, fg, "ArchivoBlack-Regular");
    text(c, b, 320, 100, 34, "#d8cfae", "BarlowCondensed-ExtraBold");
  });
}

Tex questionTex() {
  return tex(256, 320, [](Canvas& c) {
    c.shadow(Rgba("#f7c948"), 30);
    text(c, "?", 128, 160, 280, "#ffd95e", "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
    text(c, "?", 128, 160, 280, "#ffe9a0", "ArchivoBlack-Regular");
  });
}

Tex numberTex(const std::string& n, const std::string& col) {
  return tex(256, 320, [n, col](Canvas& c) {
    c.shadow(Rgba(col), 26);
    text(c, n, 128, 165, 280, col, "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
  });
}

Tex splashTex() {
  return tex(320, 320, [](Canvas& c) {
    filled(c, [&] {
      c.moveTo(160, 20);
      c.bezierCurveTo(210, 60, 250, 40, 268, 92);
      c.bezierCurveTo(300, 120, 280, 170, 300, 210);
      c.bezierCurveTo(270, 250, 220, 240, 190, 280);
      c.bezierCurveTo(150, 300, 120, 268, 80, 280);
      c.bezierCurveTo(40, 260, 52, 210, 24, 180);
      c.bezierCurveTo(10, 130, 50, 110, 44, 70);
      c.bezierCurveTo(80, 30, 120, 60, 160, 20);
    }, "#fff3c4", "#f7c948", 8);
    c.fillStyle("rgba(255,255,255,.85)");
    for (int i = 0; i < 7; i++) {
      double a = i * TAU / 7 + 0.4, r = 96 + (i % 3) * 26;
      c.beginPath(); c.arc(160 + std::cos(a) * r, 160 + std::sin(a) * r, 10 + (i % 4) * 5, 0, TAU); c.fill();
    }
  });
}

Tex arrowTex() {
  return tex(320, 128, [](Canvas& c) {
    c.shadow(Rgba("#ffd36a"), 22);
    filled(c, [&] {
      c.moveTo(16, 44); c.lineTo(196, 44); c.lineTo(196, 16); c.lineTo(304, 64);
      c.lineTo(196, 112); c.lineTo(196, 84); c.lineTo(16, 84);
    }, "#ffcf5e", "#8a5a12", 7);
    c.shadow(Rgba(0, 0, 0, 0), 0);
  });
}

Tex winTex() {
  return tex(320, 320, [](Canvas& c) {
    c.fillStyle("#0e7a35");
    c.beginPath(); c.arc(160, 160, 140, 0, TAU); c.fill();
    c.strokeStyle("#7be3a5");
    c.lineWidth(10);
    c.beginPath(); c.arc(160, 160, 128, 0, TAU); c.stroke();
    c.strokeStyle("#eaffef");
    c.lineWidth(26);
    c.lineCap("round");
    c.lineJoin("round");
    c.beginPath();
    c.moveTo(88, 162); c.lineTo(140, 214); c.lineTo(236, 104);
    c.stroke();
  });
}

Tex qualTex() {
  return tex(1024, 112, [](Canvas& c) {
    c.fillStyle("#0e7a35");
    c.fillRect(0, 0, 1024, 112);
    c.strokeStyle("#7be3a5");
    c.lineWidth(6);
    c.strokeRect(8, 8, 1008, 96);
    c.shadow(Rgba("#7be3a5"), 18);
    text(c, "QUALIFIED", 512, 58, 76, "#d9ffe6", "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
  });
}

Tex boardTexA() {
  return tex(768, 512, [](Canvas& c) {
    c.fillStyle("#123a24");
    c.fillRect(0, 0, 768, 512);
    c.strokeStyle("#e8e4d0");
    c.lineWidth(6);
    c.strokeRect(24, 24, 720, 464);
    // pitch sketch
    c.strokeRect(80, 90, 608, 330);
    c.beginPath(); c.moveTo(384, 90); c.lineTo(384, 420); c.stroke();
    c.beginPath(); c.arc(384, 255, 58, 0, TAU); c.stroke();
    c.strokeRect(80, 175, 90, 160);
    c.strokeRect(598, 175, 90, 160);
    // arrow to the left goal
    c.strokeStyle("#ff5a4a");
    c.lineWidth(10);
    c.beginPath(); c.moveTo(560, 255); c.lineTo(220, 255); c.stroke();
    filled(c, [&] { c.moveTo(220, 232); c.lineTo(160, 255); c.lineTo(220, 278); }, "#ff5a4a");
    c.shadow(Rgba("#f7c948"), 20);
    text(c, "+2", 384, 62, 64, "#ffd95e", "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
    text(c, "=  QUALIFIED", 384, 468, 46, "#d9ffe6", "BarlowCondensed-ExtraBold");
  });
}

Tex boardTexB() {
  return tex(768, 512, [](Canvas& c) {
    c.fillStyle("#123a24");
    c.fillRect(0, 0, 768, 512);
    c.strokeStyle("#e8e4d0");
    c.lineWidth(6);
    c.strokeRect(24, 24, 720, 464);
    // score box
    c.fillStyle("#0d1120");
    c.fillRect(70, 180, 200, 150);
    c.strokeStyle("#8fa4d8");
    c.strokeRect(70, 180, 200, 150);
    text(c, "2 - 2", 170, 255, 74, "#eaf6ff", "ArchivoBlack-Regular");
    // dashed line to the glowing box
    c.strokeStyle("#f7c948");
    c.lineWidth(9);
    c.setLineDash({22, 18});
    c.beginPath(); c.moveTo(290, 255); c.lineTo(500, 255); c.stroke();
    c.setLineDash({});
    filled(c, [&] { c.moveTo(500, 232); c.lineTo(556, 255); c.lineTo(500, 278); }, "#f7c948");
    // glowing extra-time box
    c.shadow(Rgba("#7be3a5"), 26);
    c.fillStyle("#0e7a35");
    c.fillRect(560, 170, 160, 170);
    c.shadow(Rgba(0, 0, 0, 0), 0);
    c.strokeStyle("#7be3a5");
    c.lineWidth(6);
    c.strokeRect(560, 170, 160, 170);
    text(c, "EXTRA", 640, 230, 44, "#d9ffe6", "ArchivoBlack-Regular");
    text(c, "TIME", 640, 288, 44, "#d9ffe6", "ArchivoBlack-Regular");
    text(c, "FIRST GOAL COUNTS DOUBLE", 384, 448, 34, "#ffd95e", "BarlowCondensed-ExtraBold");
  });
}

Tex bookPageTex() {
  return tex(768, 512, [](Canvas& c) {
    Gradient g = c.createLinearGradient(0, 0, 0, 512);
    g.addColorStop(0, "#f4ecd6").addColorStop(1, "#e4d8b8");
    c.fillStyle(Paint(g));
    c.fillRect(0, 0, 768, 512);
    c.strokeStyle("#9a7a4a");
    c.lineWidth(6);
    c.strokeRect(20, 20, 728, 472);
    text(c, "EXTRA TIME RULE", 384, 84, 48, "#3a241c", "ArchivoBlack-Regular");
    c.strokeStyle("#7b5a3a");
    c.lineWidth(3);
    for (int i = 0; i < 5; i++) {
      c.beginPath(); c.moveTo(80, 160 + i * 58); c.lineTo(688, 160 + i * 58); c.stroke();
    }
    c.fillStyle("rgba(247,201,72,.4)");
    c.fillRect(70, 268, 628, 52);
    c.shadow(Rgba("#f7c948"), 16);
    text(c, "FIRST GOAL COUNTS DOUBLE", 384, 294, 32, "#5a3a12", "BarlowCondensed-ExtraBold");
    c.shadow(Rgba(0, 0, 0, 0), 0);
  });
}

Mat glowMat(const std::string& col, double emit = 1.3) {
  return surf(col, {.pattern = Pat::None, .rough = .24, .metal = .04, .emit = emit, .emitCol = col, .key = "glow" + col});
}

N orbNode(vec3 p, const std::string& col = "#ffc65a", double r = .12) {
  N g = group();
  g->add(mesh(sphereGeo(r, 18, 12), glowMat(col, 1.15), p));
  g->add(mesh(sphereGeo(r * .55, 14, 10), surf("#fff7e2", {.pattern = Pat::None, .rough = .2, .emit = 2.0, .emitCol = "#fff2c8", .key = "orbcore"}), p));
  return g;
}

// ---------------------------------------------------------------- the stadium

static const std::vector<std::string> PAL = {"#c8b49a", "#8a9ab8", "#b8846a", "#6a7a8a", "#a86a5a", "#7a8a6a", "#c8c0b0", "#5a6a7a", "#9a8a7a", "#7a6a8a"};
static const std::vector<std::string> BAR = {"#1f57c3", "#f7c948", "#2a63d4", "#ffd95e", "#16408f", "#e8b53a"};
static const std::vector<std::string> GRE = {"#cf1f2e", "#1e9e4f", "#e03348", "#2fb563", "#8f1620", "#166b38"};
static const std::vector<std::string> SKIN = {"#c68c61", "#8d5a3b", "#a56b45", "#7a4a30", "#96603c", "#d3a077"};

struct St {
  W w;
  std::vector<N> nets;
  std::vector<vec3> netBase;
  N crowd;
  std::vector<N> flags;
  N boardA, boardB, qualPlane, winPlane;
  N clockA, clockB, hand;
  int evIdx = 0;
};

struct FieldOpt {
  std::string hs = "0", as = "0";
  std::string hs2 = "", as2 = "";
  std::string clock = "";
  std::string clockSmall = "MINUTE";
  std::string clock2 = "";
  bool qual = false;
  bool win = false;
};

static std::string crowdCol(double coord, int seed, int tier, int flipBands) {
  int k = (int)((std::fabs(coord) * 13.7 + tier * 31.3 + seed * 17.9)) % 100;
  bool barSide = flipBands ? coord < -2.0 : coord > 2.0;
  if (k < 34) return barSide ? BAR[k % BAR.size()] : GRE[k % GRE.size()];
  if (k < 44) return barSide ? GRE[k % GRE.size()] : BAR[k % GRE.size()];
  return PAL[k % PAL.size()];
}

St stadium(const FieldOpt& o) {
  St s;
  s.w = std::make_shared<World>("night");
  // Flash is a per-frame effect; clear it before the shot's event ticks add their pulses.
  s.w->tick([](double, World& q) { q.flash = 0; });
  Look& L = s.w->look;
  L.expo = 1.08; L.bloom = .28; L.bloomAt = 2.4; L.vig = .22; L.sat = 1.12;
  breathe(*s.w, {.place = "city", .time = "night", .weather = "clear", .strength = .35});

  Mat grass = surf("#27703a", {.pattern = Pat::Grass, .w = .9, .h = .9, .rough = .97, .bump = .055, .bumpScale = 22});
  Mat earth = surf("#1a2030", {.pattern = Pat::None, .rough = .98, .grime = .08, .bump = .035, .bumpScale = 12});
  Mat conc = surf("#4a4f62", {.pattern = Pat::Block, .w = .9, .h = .45, .rough = .9, .grime = .06, .bump = .025, .bumpScale = 16});
  Mat white = surf("#e8e8dc", {.pattern = Pat::None, .rough = .82, .bump = .008, .bumpScale = 18});
  Mat dark = surf("#171c2c", {.pattern = Pat::None, .rough = .68, .metal = .12, .env = .08});
  Mat steel = surf("#2a2f42", {.pattern = Pat::None, .rough = .34, .metal = .78, .bump = .008, .bumpScale = 30, .env = .12});
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .72, .grime = .04, .bump = .045, .bumpScale = 20});

  N set = group();
  set->add(box({140, .2, 120}, {0, -.34, 0}, earth));
  set->add(box({48, .3, 34}, {0, -.15, 0}, grass));
  // pitch lines
  auto line = [&](vec3 size, vec3 c) { set->add(box(size, c, white, {.r = .01})); };
  line({40.6, .024, .14}, {0, .012, 13});
  line({40.6, .024, .14}, {0, .012, -13});
  line({.14, .024, 26.6}, {20, .012, 0});
  line({.14, .024, 26.6}, {-20, .012, 0});
  line({.14, .024, 26.6}, {0, .012, 0});
  N ring = mesh(ringGeo(3.85, 4.0, 56), white, {0, .014, 0});
  ring->rot = quat::axis({1, 0, 0}, -PI / 2);
  ring->cast = false;
  set->add(ring);
  N spot = mesh(circleGeo(.16, 20), white, {0, .014, 0});
  spot->rot = quat::axis({1, 0, 0}, -PI / 2);
  spot->cast = false;
  set->add(spot);
  for (double e : {-1.0, 1.0}) {
    line({.14, .024, 14.4}, {e * 14.6, .012, 0});
    line({5.4, .024, .14}, {e * 17.3, .012, 7.2});
    line({5.4, .024, .14}, {e * 17.3, .012, -7.2});
    line({.12, .024, 8.4}, {e * 17.9, .012, 0});
    line({2.1, .024, .12}, {e * 18.95, .012, 4.2});
    line({2.1, .024, .12}, {e * 18.95, .012, -4.2});
    N ps = mesh(circleGeo(.13, 16), white, {e * 16.4, .014, 0});
    ps->rot = quat::axis({1, 0, 0}, -PI / 2);
    ps->cast = false;
    set->add(ps);
  }
  // stands: three tiers on each side
  for (int dz : {-1, 1}) for (int tier = 0; tier < 3; tier++)
    set->add(box({44, 1.1, 2.3}, {0, .55 + tier * 1.1, dz * (16.7 + tier * 2.3)}, conc, {.r = .03}));
  for (int dx : {-1, 1}) for (int tier = 0; tier < 3; tier++)
    set->add(box({2.3, 1.1, 30}, {dx * (22.7 + tier * 2.3), .55 + tier * 1.1, 0}, conc, {.r = .03}));
  // goal frames
  for (double e : {-1.0, 1.0}) {
    for (double z : {-3.0, 3.0}) set->add(mesh(cylinderGeo(.07, .07, 2.25, 10), white, {e * 20, 1.125, z}));
    set->add(box({.14, .14, 6.3}, {e * 20, 2.25, 0}, white, {.r = .04}));
    for (double z : {-3.0, 3.0}) set->add(bar({e * 20, 2.25, z}, {e * 21.7, 1.95, z}, .05, white, true));
  }
  // corner flags
  for (double e : {-1.0, 1.0}) for (double z : {-1.0, 1.0}) {
    set->add(mesh(cylinderGeo(.03, .03, 1.4, 8), steel, {e * 20, .7, z * 13}));
    set->add(box({.24, .17, .02}, {e * 20 + .13, 1.3, z * 13}, surf("#cf1f2e", {.pattern = Pat::None, .rough = .8})));
  }
  // floodlights
  Mat panelMat = glowMat("#fff4d6", 2.4);
  for (int ex : {-1, 1}) for (int ez : {-1, 1}) {
    double x = ex * 23.5, z = ez * 16.5;
    set->add(box({.5, 13.5, .5}, {x, 6.75, z}, steel));
    N head = group();
    head->pos = {x, 13.9, z};
    head->rot = quat::axis({0, 1, 0}, std::atan2(-x, -z));
    head->add(box({3.0, 1.8, .6}, {0, 0, 0}, steel));
    for (int px : {-1, 0, 1}) for (double py : {-0.45, 0.45}) {
      N pn = mesh(planeGeo(.78, .46), panelMat, {px * .95, py, .34});
      pn->cast = false;
      head->add(pn);
    }
    set->add(head);
  }
  // perimeter boards + ads
  for (int dz : {-1, 1}) {
    set->add(box({41.5, .95, .24}, {0, .475, dz * 14.1}, dark, {.r = .02}));
    set->add(decal(adTex("CARIBBEAN CUP", "1994", "#123a6a", "#f7c948"), 6.4, .8, {-10.5, .5, dz * 13.95}, {.rot = {0, dz > 0 ? PI : 0, 0}, .rough = .7, .emit = .3}));
    set->add(decal(adTex("KING PACIFIC AIR", "BRIDGETOWN", "#7a1f28", "#ffe9b0"), 6.4, .8, {10.5, .5, dz * 13.95}, {.rot = {0, dz > 0 ? PI : 0, 0}, .rough = .7, .emit = .3}));
  }
  for (int dx : {-1, 1}) {
    set->add(box({.24, .95, 27.5}, {dx * 21.3, .475, 0}, dark, {.r = .02}));
    set->add(decal(adTex("SUGAR BAY BANK", "EST. 1921", "#0e5a3a", "#d9ffe6"), 6.4, .8, {dx * 21.15, .5, -6.5}, {.rot = {0, dx > 0 ? -PI / 2 : PI / 2, 0}, .rough = .7, .emit = .3}));
    set->add(decal(adTex("ISLAND AIR", "ST. GEORGE'S", "#20305e", "#cfe0ff"), 6.4, .8, {dx * 21.15, .5, 6.5}, {.rot = {0, dx > 0 ? -PI / 2 : PI / 2, 0}, .rough = .7, .emit = .3}));
  }
  // scoreboard structure
  for (double x : {-5.8, 5.8}) set->add(box({.7, 9.2, .7}, {x, 4.6, -18.9}, steel));
  set->add(box({13.6, 5.2, .8}, {0, 9.7, -18.9}, dark, {.r = .04}));
  // clock structure
  set->add(box({.45, 6.6, .45}, {13, 3.3, -18.7}, steel));
  set->add(box({4.4, 3.4, .55}, {13, 7.5, -18.7}, dark, {.r = .04}));
  // distant buildings
  Mat bld = surf("#141a2e", {.pattern = Pat::None, .rough = .9});
  Mat winM = surf("#ffca7a", {.pattern = Pat::None, .rough = .28, .metal = .06, .emit = .45, .emitCol = "#ffbe68", .env = .12, .key = "farwin"});
  const double bx[] = {-40, -34, 36, 42, 0}, bz[] = {-26, 24, -28, 22, 34}, bh[] = {14, 18, 16, 12, 20};
  for (int i = 0; i < 5; i++) {
    set->add(box({7, bh[i], 6}, {bx[i], bh[i] / 2, bz[i]}, bld));
    for (int j = 0; j < 4; j++)
      set->add(box({.8, 1.0, .1}, {bx[i] - 2 + j * 1.4, 3 + (j % 2) * 3.4 + (i % 2) * 2, bz[i] + (bz[i] > 0 ? -3.05 : 3.05)}, winM));
  }
  s.w->add(bake(set));

  // nets (dynamic, for shaking)
  Mat netM = surf("#ffffff", {.pattern = Pat::None, .rough = .9, .map = netTex(), .blend = Blend::Alpha, .depthWrite = false, .side = Side::Double, .offset = -1, .key = "netmat"});
  for (double e : {-1.0, 1.0}) {
    N back = mesh(planeGeo(6.4, 2.2), netM, {e * 21.62, 1.1, 0});
    back->rot = quat::axis({0, 1, 0}, e > 0 ? -PI / 2 : PI / 2);
    back->cast = false;
    N top = mesh(planeGeo(1.75, 6.4), netM, {e * 20.85, 2.24, 0});
    top->rot = quat::axis({1, 0, 0}, -PI / 2 + e * 0.14);
    top->cast = false;
    N sideA = mesh(planeGeo(1.7, 2.2), netM, {e * 20.85, 1.1, 3.0});
    sideA->cast = false;
    N sideB = mesh(planeGeo(1.7, 2.2), netM, {e * 20.85, 1.1, -3.0});
    sideB->cast = false;
    for (N nn : {back, top, sideA, sideB}) {
      s.nets.push_back(nn);
      s.netBase.push_back(nn->pos);
      s.w->add(nn);
    }
  }
  // crowd (dynamic group)
  Mat bodyM = surf("#ffffff", {.pattern = Pat::None, .rough = .92, .key = "crowdbody"});
  Mat headM = surf("#ffffff", {.pattern = Pat::None, .rough = .85, .key = "crowdhead"});
  std::vector<Put> torsos, heads;
  auto rows = [&](bool alongX, double fixed, double len, int dir, int seed) {
    for (int tier = 0; tier < 3; tier++) {
      double off = fixed + dir * tier * 2.3;
      double y = 1.1 + tier * 1.1;
      int n = (int)(len / 0.55);
      for (int i = 0; i < n; i++) {
        double u = -len / 2 + 0.3 + i * 0.55;
        double x = alongX ? u : off, z = alongX ? off : u;
        int k = (i * 7 + tier * 3 + seed * 5) % 100;
        Put t;
        t.p = {x, y + 0.34, z};
        t.ry = ((i + tier) % 3 - 1) * 0.22;
        t.col = hex(crowdCol(alongX ? u : z, seed, tier, dir < 0));
        torsos.push_back(t);
        Put h;
        h.p = {x, y + 0.66, z};
        h.col = hex(SKIN[(i + seed) % SKIN.size()]);
        heads.push_back(h);
        (void)k;
      }
    }
  };
  rows(true, -16.7, 42, -1, 3);
  rows(true, 16.7, 42, 1, 7);
  rows(false, -22.7, 28, -1, 11);
  rows(false, 22.7, 28, 1, 5);
  s.crowd = group();
  N tm = many(capsuleGeo(.105, .24, 8), bodyM, torsos, false);
  N hm = many(sphereGeo(.085, 8, 6), headM, heads, false);
  s.crowd->add(tm);
  s.crowd->add(hm);
  s.w->add(s.crowd);
  // flags (dynamic pivots)
  s.flags.clear();
  const std::vector<std::string> fcols = {"#1f57c3", "#f7c948", "#cf1f2e", "#1e9e4f", "#f0e6c8", "#2a63d4"};
  const double fx[] = {-14, -4, 6, 15, -15, -5, 5, 14, -22.9, 22.9, -22.9, 22.9};
  const double fz[] = {-15.9, -15.9, -15.9, -15.9, 15.9, 15.9, 15.9, 15.9, -8, -8, 8, 8};
  for (int i = 0; i < 12; i++) {
    N fg = group();
    fg->pos = {fx[i], 1.1, fz[i]};
    fg->add(box({.035, 1.3, .035}, {0, .65, 0}, steel));
    N piv = group();
    piv->pos = {0, 1.22, 0};
    N q = mesh(planeGeo(.46, .3), surf(fcols[i % fcols.size()], {.pattern = Pat::None, .rough = .85, .key = "flag" + std::to_string(i % fcols.size())}), {0.24, 0, 0});
    q->cast = false;
    piv->add(q);
    fg->add(piv);
    s.w->add(fg);
    s.flags.push_back(piv);
  }
  // scoreboard faces
  Mat faceA = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = scoreboardTex(o.hs, o.as, false), .key = "boardA" + o.hs + o.as});
  s.boardA = mesh(planeGeo(9.2, 3.15), faceA, {0, 9.7, -18.44});
  s.boardA->cast = false;
  s.w->add(s.boardA);
  if (!o.hs2.empty()) {
    Mat faceB = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = scoreboardTex(o.hs2, o.as2, false), .key = "boardB" + o.hs2 + o.as2});
    s.boardB = mesh(planeGeo(9.2, 3.15), faceB, {0, 9.7, -18.42});
    s.boardB->cast = false;
    s.boardB->visible = false;
    s.w->add(s.boardB);
  }
  if (o.qual) {
    Mat qm = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .7, .map = qualTex(), .key = "qualband"});
    s.qualPlane = mesh(planeGeo(9.2, 0.85), qm, {0, 7.5, -18.4});
    s.qualPlane->cast = false;
    s.w->add(s.qualPlane);
  }
  if (o.win) {
    Mat wm = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .8, .map = winTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "winmark"});
    s.winPlane = mesh(planeGeo(1.8, 1.8), wm, {3.6, 12.35, -18.35});
    s.winPlane->cast = false;
    s.w->add(s.winPlane);
  }
  // clock faces + hand
  if (!o.clock.empty()) {
    Mat cf = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = clockTex(o.clock, o.clockSmall), .key = "clockA" + o.clock});
    s.clockA = mesh(planeGeo(2.9, 2.15), cf, {13, 7.5, -18.38});
    s.clockA->cast = false;
    s.w->add(s.clockA);
    if (!o.clock2.empty()) {
      Mat cf2 = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = clockTex(o.clock2, o.clockSmall), .key = "clockB" + o.clock2});
      s.clockB = mesh(planeGeo(2.9, 2.15), cf2, {13, 7.5, -18.36});
      s.clockB->cast = false;
      s.clockB->visible = false;
      s.w->add(s.clockB);
    }
    s.hand = group();
    s.hand->pos = {13, 7.5, -18.3};
    N hb = box({.07, 1.05, .05}, {0, .45, 0}, surf("#eaf6ff", {.pattern = Pat::None, .rough = .4, .emit = .4}));
    hb->cast = false;
    s.hand->add(hb);
    s.w->add(s.hand);
  }
  // lamps: four floodlight pools + one fill + one event slot
  s.w->lamps = {
    {{-19.3, 13.2, -13.6}, hex("#e8efff"), 3.1, 46},
    {{19.3, 13.2, -13.6}, hex("#e8efff"), 3.1, 46},
    {{-19.3, 13.2, 13.6}, hex("#e8efff"), 3.1, 46},
    {{19.3, 13.2, 13.6}, hex("#e8efff"), 3.1, 46},
    {{0, 9.5, 0}, hex("#dfe8ff"), 1.15, 38},
    {{0, 3.4, 4.5}, hex("#ff3a2a"), 0.0, 18},
  };
  s.evIdx = 5;
  s.w->nearShadow = {{0, 0.6, 0}, 34};
  return s;
}

// ---------------------------------------------------------------- shot helpers

std::shared_ptr<Actor> addP(World& w, const char* name, vec3 at, double base = 0, double turn = .35, bool seated = false) {
  auto a = w.keep(std::make_shared<Actor>(name, ActorOpt{.at = at, .base = base, .turn = turn, .seated = seated}));
  w.add(a->node);
  return a;
}

N ballNode() {
  static Mat m = surf("#ffffff", {.pattern = Pat::None, .rough = .38, .map = ballTex(), .env = .1, .key = "ballmat"});
  N b = mesh(sphereGeo(.11, 16, 12), m);
  return b;
}

void flyBall(World& w, N ball, vec3 p0, vec3 land, double t0, double t1, double arc = 1.2) {
  w.tick([=](double t, World& q) {
    if (t <= t0) { ball->pos = p0; return; }
    double u = clamp((t - t0) / (t1 - t0), 0, 1);
    vec3 p = mix(p0, land, u);
    p.y += arc * 4 * u * (1 - u);
    if (u >= 1) p.y = land.y;
    ball->pos = p;
  });
}

void shakeNets(World& w, St& s, double tHit, double amp = 0.07) {
  w.tick([=](double t, World& q) {
    double k = t < tHit ? 0 : amp * std::sin(46 * (t - tHit)) * std::exp(-6.5 * (t - tHit));
    for (size_t i = 0; i < s.nets.size(); i++) {
      int e = i < 4 ? -1 : 1;
      s.nets[i]->pos = s.netBase[i] + vec3{e * k * 0.5, k * 0.15, k * (i % 2 ? -0.6 : 0.6)};
    }
  });
}

void crowdBob(World& w, St& s, double energy = 1.0, double tJump = -1, double jumpAmp = 0, double freezeAt = -1) {
  w.tick([=](double t, World& q) {
    double e = energy * (freezeAt > 0 && t > freezeAt ? 0 : 1);
    double y = e * (0.03 * std::sin(2.4 * t) + 0.02 * std::sin(3.7 * t + 1.3));
    if (tJump >= 0 && t > tJump) y += jumpAmp * std::exp(-3.0 * (t - tJump)) * std::abs(std::sin(9 * (t - tJump)));
    s.crowd->pos.y = y;
    for (size_t i = 0; i < s.flags.size(); i++) s.flags[i]->rot = quat::axis({0, 0, 1}, 0.3 * std::sin(2.8 * t + i * 1.7));
  });
}

void flipBoards(World& w, St& s, double tFlip, double flashK = 0.28) {
  w.tick([=](double t, World& q) {
    bool after = t >= tFlip;
    if (s.boardA) s.boardA->visible = !after;
    if (s.boardB) s.boardB->visible = after;
    q.flash = std::max(q.flash, flashK * flashAt(t, tFlip));
  });
}

void clockFlip(World& w, St& s, double tFlip) {
  w.tick([=](double t, World& q) {
    bool after = t >= tFlip;
    if (s.clockA) s.clockA->visible = !after;
    if (s.clockB) s.clockB->visible = after;
  });
}

void handTick(World& w, St& s, double speed = 0.9) {
  if (!s.hand) return;
  w.tick([=](double t, World& q) { s.hand->rot = quat::axis({0, 0, 1}, -speed * t); });
}

void qualPulse(World& w, St& s, const std::string& col, double k, double hz = 9) {
  w.tick([=](double t, World& q) {
    if (s.qualPlane) s.qualPlane->visible = std::sin(hz * t) > -0.25;
    q.lamps[s.evIdx] = Lamp{{0, 6.5, -14}, hex(col), k * (0.7 + 0.3 * std::sin(hz * t)), 26};
  });
}

void redPulse(World& w, St& s, double t0) {
  w.tick([=](double t, World& q) {
    double k = smoothstep(t0, t0 + 0.3, t) * (2.4 + 0.9 * std::sin(15 * t));
    q.lamps[s.evIdx] = Lamp{{0, 3.4, 4.5}, hex("#ff3a2a"), k, 20};
  });
}

// ================================================================ the shots

std::shared_ptr<World> defenderKickShot() {
  St st = stadium({.hs = "2", .as = "1"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-18.4, 0, 1.3}, -2.5, 0.35);
  auto keep = addP(w, "bar_keep", {-19.3, 0, -1.4}, 0.5, 0.4);
  N ball = ballNode();
  ball->pos = {-18.0, 0.11, 1.0};
  w.add(ball);
  def->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.3, 0}})
      .key({.t = 0.32, .dur = 0.2, .yaw = -0.5, .gaze = vec2{-0.5, -0.1}})
      .key({.t = 0.6, .dur = 0.12, .pose = "stepIn", .lean = 4});
  keep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"})
        .key({.t = 0.68, .dur = 0.14, .pose = "brace", .lean = -6})
        .key({.t = 1.12, .dur = 0.15, .face = "deadpan"}).blink({0.4, 1.0});
  flyBall(w, ball, {-18.0, 0.11, 1.0}, {-21.3, 0.45, 2.1}, 0.64, 1.02, 0.7);
  shakeNets(w, st, 1.02, 0.08);
  crowdBob(w, st, 0.7);
  def->live(w);
  keep->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-14.2, 1.05, 5.4}, .look = vec3{-18.4, 1.05, 0.8}, .fov = 62},
      {.t = 1.12, .p = {-16.6, 0.85, 3.3}, .look = vec3{-20.6, 0.85, 1.5}, .fov = 56, .move = 0.42, .ease = "soft", .creep = 0.03}});
  return st.w;
}

std::shared_ptr<World> qualifiedFlashShot() {
  St st = stadium({.hs = "2", .as = "1", .qual = true});
  World& w = *st.w;
  auto p1 = addP(w, "bar_out1", {-1.5, 0, 1.5}, 0.25, 0.4);
  auto p2 = addP(w, "bar_out2", {0.2, 0, 2.2}, 0.15, 0.4);
  auto cap = addP(w, "bar_cap", {1.8, 0, 1.2}, 0.3, 0.4);
  auto def = addP(w, "bar_def", {2.6, 0, 2.0}, 0.35, 0.4);
  p1->key({.t = 0, .dur = 0, .face = "nervous", .pose = "pockets"}).key({.t = 0.7, .dur = 0.3, .tilt = 3}).blink({0.5, 1.1});
  p2->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed"}).key({.t = 0.9, .dur = 0.25, .yaw = 0.3}).blink({0.6});
  cap->key({.t = 0, .dur = 0, .face = "stern", .pose = "hipsHands"}).key({.t = 0.8, .dur = 0.2, .gaze = vec2{0.4, -0.4}}).blink({0.45});
  def->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 1.0, .dur = 0.2, .yaw = -0.3}).blink({0.7});
  qualPulse(w, st, "#3aff7a", 2.2, 8);
  crowdBob(w, st, 0.8);
  p1->live(w); p2->live(w); cap->live(w); def->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {6, 1.5, 7.5}, .look = vec3{0.5, 1.4, 1.0}, .fov = 64},
      {.t = 1.05, .p = {4.5, 1.35, 6.2}, .look = vec3{0.9, 1.3, 1.7}, .fov = 60, .move = 0.3, .ease = "snap"}});
  return st.w;
}

std::shared_ptr<World> standsFlyoverShot() {
  St st = stadium({.hs = "0", .as = "0"});
  World& w = *st.w;
  N ad = mesh(planeGeo(7, 1.8), surf("#ffffff", {.pattern = Pat::None, .rough = .6, .emit = .45, .map = adTex("CARIBBEAN CUP", "1994", "#123a6a", "#f7c948"), .key = "wipead"}), {-21.5, 8.4, 6.8});
  ad->rot = euler(0, -1.0, 0.08);
  ad->cast = false;
  w.add(ad);
  auto p1 = addP(w, "bar_out1", {-5, 0, 0}, 1.2, 0.5);
  auto p2 = addP(w, "bar_out2", {-3.4, 0, -1.2}, 1.0, 0.5);
  p1->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"});
  p2->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).blink({0.8});
  crowdBob(w, st, 1.1, 0.9, 0.12);
  p1->live(w); p2->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-11, 4.2, 6}, .look = vec3{-4.4, 1.4, -0.5}, .fov = 60},
      {.t = 1.5, .p = {-6.2, 1.9, 3.6}, .look = vec3{-4.2, 1.35, -0.6}, .fov = 58, .move = 1.4, .ease = "soft", .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> lineupShot() {
  St st = stadium({.hs = "0", .as = "0"});
  World& w = *st.w;
  struct Row { const char* nm; double x; const char* face; const char* pose; };
  const Row row[] = {
      {"bar_cap", -3.8, "stern", "hipsHands"},
      {"bar_def", -1.9, "stern", "relaxed"},
      {"bar_out1", 0, "content", "handOnHip"},
      {"bar_out2", 1.9, "stern", "pockets"},
      {"bar_keep", 3.8, "notice", "relaxed"},
  };
  for (const Row& r : row) {
    auto a = addP(w, r.nm, {r.x, 0, 2}, 0.15 + r.x * 0.02, 0.3);
    a->key({.t = 0, .dur = 0, .face = r.face, .pose = r.pose});
    a->key({.t = 1.0 + r.x * 0.05, .dur = 0.25, .tilt = 2});
    a->blink({0.6 + r.x * 0.1, 1.7});
    a->live(w);
  }
  crowdBob(w, st, 0.7);
  w.camera = [=](double t, Camera& c) {
    double u = clamp(t / 2.1, 0.0, 1.0);
    c.pos = {0, 1.55 - 0.05 * u, 13.9 - 0.5 * u};
    c.lookAt({0, 1.95, -18.5});
    c.fov = 70;
  };
  return st.w;
}

std::shared_ptr<World> needTwoShot() {
  St st = stadium({.hs = "0", .as = "0"});
  World& w = *st.w;
  auto coach = addP(w, "bar_coach", {-3.6, 0, 3.6}, 0.35, 0.4);
  coach->key({.t = 0, .dur = 0, .face = "stern", .pose = "point", .yaw = 0.2}).blink({0.7});
  N two = mesh(planeGeo(.5, .62), surf("#ffffff", {.pattern = Pat::None, .rough = .6, .emit = .6, .map = numberTex("2", "#f7c948"), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "twocard"}), {-3.05, 1.95, 3.95});
  two->rot = euler(0, 0.3, 0);
  two->cast = false;
  two->visible = false;
  w.add(two);
  auto g1 = addP(w, "gre_stk", {3.0, 0, 3.2}, -0.3, 0.4);
  auto g2 = addP(w, "gre_out1", {4.9, 0, 3.8}, -0.4, 0.4);
  auto g3 = addP(w, "gre_out2", {1.2, 0, 4.2}, -0.25, 0.4);
  g1->key({.t = 0, .dur = 0, .face = "smug", .pose = "pockets"}).blink({0.5});
  g2->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed"});
  g3->key({.t = 0, .dur = 0, .face = "smug", .pose = "handOnHip"}).blink({0.8});
  w.tick([=](double t, World& q) {
    two->visible = t > 0.28;
    double sc = track({{0.28, 0.0}, {0.45, 1.25}, {0.62, 1.0}}, t);
    two->scl = {sc, sc, 1};
  });
  crowdBob(w, st, 0.6);
  coach->live(w); g1->live(w); g2->live(w); g3->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-1.5, 1.45, 8.2}, .look = vec3{-3.5, 1.45, 3.6}, .fov = 62},
      {.t = 0.82, .p = {3.1, 1.55, 8.4}, .look = vec3{3.0, 1.35, 3.3}, .fov = 62, .move = 0.26, .ease = "snap", .via = vec3{1.2, 1.6, 7.2}}});
  return st.w;
}

std::shared_ptr<World> tacticsBoardShot() {
  St st = stadium({.hs = "0", .as = "0"});
  World& w = *st.w;
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  Mat dark = surf("#1d2438", {.pattern = Pat::None, .rough = .7});
  N set = group();
  set->add(box({1.7, 1.05, 1.3}, {0, .52, 0}, wood, {.r = .03}));
  set->add(box({3.6, 2.3, .16}, {0, 1.95, -1.2}, dark, {.r = .03}));
  set->add(decal(boardTexA(), 3.4, 2.27, {0, 1.95, -1.1}, {.rough = .8, .emit = .12}));
  w.add(bake(set));
  auto coach = addP(w, "bar_coach", {-2.4, 0, 0.4}, 0.6, 0.4);
  coach->key({.t = 0, .dur = 0, .face = "stern", .pose = "point", .yaw = 0.3}).blink({0.8});
  crowdBob(w, st, 0.6);
  coach->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {0.3, 2.1, 3.2}, .look = vec3{0, 1.95, -1.2}, .fov = 62},
      {.t = 1.15, .p = {4.5, 2.3, 7.5}, .look = vec3{0, 1.4, -0.5}, .fov = 68, .move = 0.5, .ease = "soft", .creep = 0.04}});
  return st.w;
}

std::shared_ptr<World> scoreTwoNilShot() {
  St st = stadium({.hs = "2", .as = "0"});
  World& w = *st.w;
  auto p1 = addP(w, "bar_out1", {-4.2, 0, -1.2}, 0.3, 0.45);
  auto p2 = addP(w, "bar_out2", {-1.8, 0, 0.6}, 0.2, 0.45);
  auto cap = addP(w, "bar_cap", {0.6, 0, -1.2}, 0.25, 0.45);
  auto def = addP(w, "bar_def", {3.0, 0, 0.8}, 0.35, 0.45);
  p1->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}).key({.t = 0.95, .dur = 0.12, .pose = "star", .pop = 0.8}).blink({0.5});
  p2->key({.t = 0, .dur = 0, .face = "laugh", .pose = "relaxed"}).key({.t = 1.1, .dur = 0.12, .pose = "wave", .pop = 0.6});
  cap->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}).key({.t = 0.9, .dur = 0.12, .pose = "armsUp", .pop = 0.9});
  def->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed"}).key({.t = 1.0, .dur = 0.12, .pose = "star", .pop = 0.7}).blink({0.6});
  redPulse(w, st, 1.15);
  crowdBob(w, st, 1.2, 0.95, 0.15);
  p1->live(w); p2->live(w); cap->live(w); def->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {0.2, 4.5, -7}, .look = vec3{0, 8.6, -18.5}, .fov = 70},
      {.t = 0.85, .p = {1.0, 1.2, 7.5}, .look = vec3{-0.5, 1.3, -0.5}, .fov = 68, .move = 0.55, .ease = "soft", .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> grenadaStrikeShot() {
  St st = stadium({.hs = "2", .as = "0"});
  World& w = *st.w;
  auto stk = addP(w, "gre_stk", {-6.5, 0, 5.2}, -1.95, 0.4);
  auto keep = addP(w, "bar_keep", {-19.4, 0, 0.6}, 1.3, 0.45);
  N ball = ballNode();
  ball->pos = {-8.0, 0.11, 4.6};
  w.add(ball);
  stk->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"})
      .key({.t = 0.02, .dur = 0.42, .ease = "linear", .at = vec3{-8.2, 0, 4.7}, .walk = 1})
      .key({.t = 0.48, .dur = 0.1, .pose = "stepIn", .lean = 5}).blink({0.3});
  keep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"})
        .key({.t = 0.52, .dur = 0.14, .face = "shock", .pose = "star", .lean = -14})
        .key({.t = 0.54, .dur = 0.45, .ease = "linear", .at = vec3{-19.8, 0, -1.2}, .walk = 1});
  flyBall(w, ball, {-8.0, 0.11, 4.6}, {-21.3, 0.55, -2.2}, 0.52, 0.95, 1.5);
  shakeNets(w, st, 0.95, 0.09);
  std::vector<N> puffs;
  Mat pm = surf("#d8cfae", {.pattern = Pat::None, .rough = .9, .key = "dustm"});
  for (int i = 0; i < 5; i++) {
    N pf = mesh(sphereGeo(.05, 8, 6), pm, {-8.2, 0.08, 4.7});
    pf->cast = false;
    pf->visible = false;
    w.add(pf);
    puffs.push_back(pf);
  }
  w.tick([=](double t, World& q) {
    for (int i = 0; i < 5; i++) {
      N pf = puffs[i];
      pf->visible = t > 0.5 && t < 1.3;
      double u = clamp((t - 0.5) / 0.8, 0, 1);
      double a = i * TAU / 5 + 0.4;
      pf->pos = {-8.2 + std::cos(a) * u * 1.1, 0.08 + u * (1 - u) * 1.2, 4.7 + std::sin(a) * u * 1.1};
    }
  });
  crowdBob(w, st, 0.9);
  stk->live(w); keep->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-4.2, 1.3, 7.0}, .look = vec3{-8.2, 1.0, 4.6}, .fov = 60},
      {.t = 0.95, .p = {-12.2, 1.25, 4.6}, .look = vec3{-18.6, 1.0, -0.4}, .fov = 58, .move = 0.4, .ease = "soft", .creep = 0.04}});
  return st.w;
}

std::shared_ptr<World> flipTwoOneShot() {
  St st = stadium({.hs = "2", .as = "0", .hs2 = "2", .as2 = "1", .clock = "83"});
  World& w = *st.w;
  auto g1 = addP(w, "gre_out1", {5.0, 0, -4.2}, -0.4, 0.45);
  auto g2 = addP(w, "gre_out2", {7.2, 0, -2.8}, -0.5, 0.45);
  g1->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}).key({.t = 0.5, .dur = 0.12, .pose = "star", .pop = 0.7});
  g2->key({.t = 0, .dur = 0, .face = "laugh", .pose = "relaxed"}).key({.t = 0.6, .dur = 0.12, .pose = "wave"});
  flipBoards(w, st, 0.42);
  handTick(w, st, 1.1);
  crowdBob(w, st, 1.3, 0.45, 0.18);
  g1->live(w); g2->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {0.2, 4.5, -7}, .look = vec3{0, 8.6, -18.5}, .fov = 70},
      {.t = 0.72, .p = {7.5, 3.2, -9}, .look = vec3{12, 6.8, -18.5}, .roll = 0.05, .fov = 66, .move = 0.26, .ease = "snap"}});
  return st.w;
}

std::shared_ptr<World> standsShockShot() {
  St st = stadium({.hs = "2", .as = "1"});
  World& w = *st.w;
  auto f1 = addP(w, "fan_man", {-3.8, 1.1, -16.2}, 0.1, 0.4);
  auto f2 = addP(w, "bar_out2", {-1.4, 1.1, -16.4}, 0.15, 0.4);
  auto f3 = addP(w, "gre_out1", {1.8, 1.1, -16.2}, 0.05, 0.4);
  f1->key({.t = 0, .dur = 0, .face = "terror", .pose = "star", .shake = 1}).key({.t = 0.2, .dur = 0.1, .pop = 0.5});
  f2->key({.t = 0, .dur = 0, .face = "shock", .pose = "star", .shake = 1, .sweat = 1}).key({.t = 0.3, .dur = 0.1, .pop = 0.4});
  f3->key({.t = 0, .dur = 0, .face = "shock", .pose = "star"}).key({.t = 0.4, .dur = 0.1, .pop = 0.4}).blink({0.9});
  crowdBob(w, st, 1.6, 0.18, 0.35);
  f1->live(w); f2->live(w); f3->live(w);
  auto path = cameraPath({{.t = 0, .p = {-7.5, 6.8, -5.5}, .look = vec3{0, 4.2, -18.5}, .roll = 0.07, .fov = 72, .creep = 0.12}});
  w.camera = [=](double t, Camera& c) {
    path(t, c);
    double k = 0;
    for (double kk : {0.18, 0.9, 1.7}) if (t >= kk) k += 0.03 * std::sin(47 * (t - kk)) * std::exp(-6 * (t - kk));
    c.pos = c.pos + vec3{k, k * 0.7, 0};
  };
  return st.w;
}

std::shared_ptr<World> backPassesShot() {
  St st = stadium({.hs = "2", .as = "1", .clock = "87"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-17.2, 0, 2.4}, 1.9, 0.4);
  auto out1 = addP(w, "bar_out1", {-15.2, 0, -1.8}, 2.4, 0.4);
  auto keep = addP(w, "bar_keep", {-19.5, 0, -0.6}, 1.4, 0.4);
  def->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed"}).key({.t = 0.55, .dur = 0.2, .yaw = 0.3}).blink({0.4, 1.1});
  out1->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.6, .dur = 0.2, .yaw = -0.3}).blink({0.7});
  keep->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed"}).blink({0.5});
  N ball = ballNode();
  ball->pos = {-17.2, 0.11, 2.4};
  w.add(ball);
  struct Seg { vec3 a, b; double t0, t1, arc; };
  const Seg segs[] = {
      {{-17.2, 0.11, 2.4}, {-15.2, 0.11, -1.8}, 0.12, 0.52, 0.5},
      {{-15.2, 0.11, -1.8}, {-19.5, 0.11, -0.6}, 0.62, 1.0, 0.45},
      {{-19.5, 0.11, -0.6}, {-17.2, 0.11, 2.4}, 1.1, 1.44, 0.5},
  };
  w.tick([=](double t, World& q) {
    if (t <= segs[0].t0) { ball->pos = segs[0].a; return; }
    for (const Seg& s : segs) {
      if (t >= s.t0 && t <= s.t1) {
        double u = (t - s.t0) / (s.t1 - s.t0);
        vec3 p = mix(s.a, s.b, u);
        p.y += s.arc * 4 * u * (1 - u);
        ball->pos = p;
        return;
      }
    }
    ball->pos = segs[2].b;
  });
  handTick(w, st, 1.4);
  crowdBob(w, st, 0.5);
  def->live(w); out1->live(w); keep->live(w);
  w.camera = cameraPath({{.t = 0, .p = {-9.5, 8.5, 7.5}, .look = vec3{-16.5, 0.8, 0}, .fov = 66, .creep = 0.08}});
  return st.w;
}

std::shared_ptr<World> minute87Shot() {
  St st = stadium({.hs = "2", .as = "1", .clock = "86", .clock2 = "87"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-15.8, 0, 2.6}, -2.3, 0.35);
  auto keep = addP(w, "bar_keep", {-19.3, 0, -0.8}, 1.3, 0.4);
  def->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"})
      .key({.t = 1.2, .dur = 0.74, .ease = "linear", .at = vec3{-18.6, 0, 0.9}, .walk = 1}).blink({0.5});
  keep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).blink({0.8});
  clockFlip(w, st, 0.75);
  w.tick([=](double t, World& q) { q.flash = std::max(q.flash, 0.18 * flashAt(t, 0.75)); });
  handTick(w, st, 1.4);
  crowdBob(w, st, 0.6);
  def->live(w); keep->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-11, 2.2, 7.5}, .look = vec3{-14, 2.5, -4}, .fov = 66},
      {.t = 0.5, .p = {6.5, 4.2, -8}, .look = vec3{8, 6.8, -18.5}, .fov = 68, .move = 0.45, .ease = "soft"},
      {.t = 1.25, .p = {-13.5, 1.2, 5.5}, .look = vec3{-18.2, 1.1, 0.8}, .fov = 62, .move = 0.45, .ease = "soft", .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> slowOwnGoalShot() {
  St st = stadium({.hs = "2", .as = "1", .clock = "87"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-17.7, 0, 1.5}, -2.35, 0.35);
  auto keep = addP(w, "bar_keep", {-19.3, 0, -0.5}, 1.2, 0.4);
  N ball = ballNode();
  ball->pos = {-17.35, 0.11, 1.3};
  w.add(ball);
  def->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"})
      .key({.t = 0.38, .dur = 0.1, .pose = "stepIn", .lean = 4});
  keep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"})
        .key({.t = 0.45, .dur = 0.5, .ease = "linear", .at = vec3{-19.55, 0, -1.5}, .walk = 1})
        .key({.t = 0.75, .dur = 0.14, .face = "deadpan", .tilt = 7});
  flyBall(w, ball, {-17.35, 0.11, 1.3}, {-21.2, 0.42, 1.9}, 0.40, 0.92, 0.9);
  shakeNets(w, st, 0.92, 0.08);
  handTick(w, st, 1.2);
  crowdBob(w, st, 0.4);
  def->live(w); keep->live(w);
  w.camera = cameraPath({{.t = 0, .p = {-15.4, 0.95, 4.8}, .look = vec3{-18.9, 0.9, 0.9}, .fov = 58, .creep = 0.08}});
  return st.w;
}

std::shared_ptr<World> flipTwoTwoShot() {
  St st = stadium({.hs = "2", .as = "1", .hs2 = "2", .as2 = "2"});
  World& w = *st.w;
  auto p1 = addP(w, "bar_out1", {-17, 0, 4.2}, 1.6, 0.4);
  auto p2 = addP(w, "bar_out2", {-14.8, 0, 5.2}, 1.4, 0.4);
  N ball = ballNode();
  ball->pos = {-21.3, 0.3, 1.7};
  w.add(ball);
  p1->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed"});
  p2->key({.t = 0, .dur = 0, .face = "dazed", .pose = "relaxed"});
  flipBoards(w, st, 0.38);
  shakeNets(w, st, 0.05, 0.04);
  crowdBob(w, st, 1.0, -1, 0, 0.38);
  p1->live(w); p2->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-13.5, 1.5, 7.5}, .look = vec3{-16.5, 1.3, 3.5}, .fov = 64},
      {.t = 0.95, .p = {-1, 3.0, 6.5}, .look = vec3{0, 7.0, -18.5}, .fov = 60, .move = 0.5, .ease = "soft", .creep = 0.04}});
  return st.w;
}

std::shared_ptr<World> captainFuryShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  auto fan = addP(w, "fan_man", {-3.2, 0, 7.2}, 0.2, 0.4);
  auto cap = addP(w, "bar_cap", {1.8, 0, 1.2}, 0.25, 0.4);
  auto p1 = addP(w, "bar_out1", {-0.8, 0, -2.2}, 0.2, 0.4);
  auto def = addP(w, "bar_def", {3.6, 0, -1.4}, 0.3, 0.4);
  Mat cupM = surf("#e08a3a", {.pattern = Pat::None, .rough = .5});
  N cup = mesh(cylinderGeo(.045, .038, .11, 10), cupM, {-3.05, 0.95, 7.12});
  w.add(cup);
  fan->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.25, .dur = 0.1, .face = "shock"});
  cap->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"})
      .key({.t = 0.7, .dur = 0.12, .face = "angry", .pose = "armsUp", .lean = 5, .talk = "angry"})
      .key({.t = 1.6, .dur = 0.12, .talk = "off", .face = "stern"}).blink({0.4});
  p1->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed"}).blink({0.6});
  def->key({.t = 0, .dur = 0, .face = "terror", .pose = "brace"});
  w.tick([=](double t, World& q) {
    double u = clamp((t - 0.22) / 0.4, 0, 1);
    cup->pos.y = 0.95 - 0.89 * u * u;
    cup->rot = quat::axis({0, 0, 1}, 4.2 * u);
  });
  crowdBob(w, st, 1.2, 0.75, 0.12);
  fan->live(w); cap->live(w); p1->live(w); def->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-1.5, 1.4, 9.5}, .look = vec3{-2.6, 1.15, 6.8}, .fov = 60},
      {.t = 0.72, .p = {2.9, 1.55, 5.2}, .look = vec3{1.6, 1.42, 1.0}, .fov = 62, .move = 0.1, .ease = "snap", .creep = 0.06}});
  return st.w;
}

std::shared_ptr<World> freezeQuestionShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  auto cap = addP(w, "bar_cap", {1.6, 0, 1.0}, 0.25, 0.4);
  cap->key({.t = 0, .dur = 0, .face = "angry", .pose = "point", .yaw = 0.3});
  N q = mesh(planeGeo(.75, .95), surf("#ffffff", {.pattern = Pat::None, .rough = .6, .emit = .8, .map = questionTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "qmark"}), {1.75, 2.35, 1.05});
  q->rot = euler(0, 0.2, 0);
  q->cast = false;
  q->visible = false;
  w.add(q);
  w.tick([=](double t, World& q2) {
    double k = smoothstep(0.2, 0.45, t);
    q2.look.expo = lerp(1.08, 0.98, k);
    q2.look.sat = lerp(1.12, 1.0, k);
    q->visible = t > 0.42;
    double sc = track({{0.42, 0.0}, {0.6, 1.2}, {0.8, 1.0}}, t);
    q->scl = {sc, sc, 1};
    q->pos.y = 2.35 + 0.03 * std::sin(3 * t);
  });
  crowdBob(w, st, 0.3);
  cap->live(w);
  w.camera = cameraPath({{.t = 0, .p = {2.7, 1.5, 4.8}, .look = vec3{1.6, 1.55, 1.0}, .fov = 62, .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> orbitArrowsShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-17.8, 0, 1.4}, -2.35, 0.2);
  def->key({.t = 0, .dur = 0, .face = "stern", .pose = "stepIn"});
  Mat arrowM = surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = arrowTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "arrowmat"});
  N a1 = mesh(planeGeo(.95, .38), arrowM, {-19.9, 2.75, 1.4});
  a1->rot = euler(0, -PI / 2, 0.1);
  a1->cast = false;
  N a2 = mesh(planeGeo(.95, .38), arrowM, {-14.5, 2.75, 1.4});
  a2->rot = euler(0, PI / 2, -0.1);
  a2->cast = false;
  w.add(a1);
  w.add(a2);
  w.tick([=](double t, World& q) {
    a1->pos.y = 2.75 + 0.05 * std::sin(2.2 * t);
    a2->pos.y = 2.75 + 0.05 * std::sin(2.2 * t + 1.5);
  });
  crowdBob(w, st, 0.5);
  def->live(w);
  w.camera = [=](double t, Camera& c) {
    double a = -0.55 + 1.62 * t;
    c.pos = {-17.2 + 3.4 * std::cos(a), 1.55, 1.4 + 3.4 * std::sin(a)};
    c.lookAt({-17.4, 1.15, 1.4});
    c.fov = 64;
  };
  return st.w;
}

std::shared_ptr<World> rulesBookShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  Mat leather = surf("#5a2c22", {.pattern = Pat::Leather, .w = .5, .h = .5, .rough = .78, .bump = .035, .bumpScale = 18});
  N set = group();
  set->add(box({1.7, 1.05, 1.3}, {0, .52, 0}, wood, {.r = .03}));
  set->add(box({1.9, .16, 1.35}, {0, 1.1, 0}, leather, {.r = .04}));
  w.add(bake(set));
  Mat pageM = surf("#ffffff", {.pattern = Pat::None, .rough = .85, .map = bookPageTex(), .emit = .1, .key = "pageL"});
  N pl = mesh(planeGeo(1.5, 1.05), pageM, {-0.78, 1.2, 0.05});
  pl->rot = euler(-1.15, 0, 0.06);
  pl->cast = false;
  N pr = mesh(planeGeo(1.5, 1.05), pageM, {0.78, 1.2, 0.05});
  pr->rot = euler(-1.15, 0, -0.06);
  pr->cast = false;
  w.add(pl);
  w.add(pr);
  w.lamps.push_back({{0, 2.3, 0.7}, hex("#ffe9b0"), 1.3, 6});
  crowdBob(w, st, 0.5);
  w.camera = cameraPath({
      {.t = 0, .p = {1.6, 2.8, 4.6}, .look = vec3{-0.2, 1.25, 0}, .fov = 64},
      {.t = 0.8, .p = {0.1, 2.6, 5.2}, .look = vec3{0, 1.05, 0.05}, .fov = 60, .move = 0.55, .ease = "soft", .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> goldenBallShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  N set = group();
  set->add(box({.9, .12, .7}, {0, .06, -0.6}, wood, {.r = .03}));
  set->add(box({.16, 1.1, .16}, {0, .6, -0.6}, wood));
  w.add(bake(set));
  N face = mesh(planeGeo(2.2, 1.6), surf("#ffffff", {.pattern = Pat::None, .rough = .5, .emit = .6, .map = clockTex("ET", "EXTRA TIME"), .key = "etclock"}), {0, 1.65, -0.6});
  face->cast = false;
  w.add(face);
  N gold = orbNode({0, 4.6, -0.38}, "#ffd36a", 0.2);
  w.add(gold);
  Mat whiteM = surf("#f2efe6", {.pattern = Pat::None, .rough = .38, .map = ballTex(), .env = .1, .key = "whiteball"});
  std::vector<N> balls;
  for (double dx : {-1.45, 1.45}) {
    N b2 = mesh(sphereGeo(.14, 14, 10), whiteM, {dx, 1.05, -0.38});
    b2->visible = false;
    w.add(b2);
    balls.push_back(b2);
  }
  auto star = std::make_shared<Star>(7, true, "#fff2c8");
  w.add(star->node);
  w.tick([=](double t, World& q) {
    double dy = smoothstep(0.15, 1.0, t);
    gold->pos = {0, 4.6 - 2.8 * dy, -0.38 + 0.9 * dy};
    q.flash = std::max(q.flash, 0.4 * flashAt(t, 1.05));
    bool split = t >= 1.08;
    gold->visible = !split;
    double sc = track({{1.08, 0.0}, {1.25, 1.2}, {1.4, 1.0}}, t);
    for (N b2 : balls) { b2->visible = split; b2->scl = {sc, sc, 1}; }
  });
  w.lateTick([=](double t, World& q) { star->show(flashAt(t, 1.05), {0, 1.8, 0.52}, 0.6, q); });
  crowdBob(w, st, 0.5);
  w.camera = cameraPath({{.t = 0, .p = {0.7, 2.3, 4.8}, .look = vec3{0, 1.9, -0.6}, .fov = 64, .creep = 0.06}});
  return st.w;
}

std::shared_ptr<World> oneBecomesTwoShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  auto def = addP(w, "bar_def", {-19.5, 0, 2.6}, 1.7, 0.4);
  auto keep = addP(w, "bar_keep", {-19.3, 0, -1.6}, 1.5, 0.4);
  def->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"});
  keep->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"});
  N gold = orbNode({-19.8, 1.5, 0.5}, "#ffd36a", 0.28);
  w.add(gold);
  N b1 = ballNode();
  b1->pos = {-19.8, 1.5, 0.5};
  b1->scl = {2.4, 2.4, 2.4};
  b1->visible = false;
  w.add(b1);
  N b2 = ballNode();
  b2->pos = {-19.8, 1.5, 0.5};
  b2->scl = {2.4, 2.4, 2.4};
  b2->visible = false;
  w.add(b2);
  N splash = mesh(planeGeo(1.2, 1.2), surf("#ffffff", {.pattern = Pat::None, .rough = .7, .emit = .5, .map = splashTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "splash"}), {-19.8, 1.5, 0.5});
  splash->rot = euler(0, PI / 2, 0);
  splash->cast = false;
  splash->visible = false;
  w.add(splash);
  auto star = std::make_shared<Star>(7, true, "#fff2c8");
  w.add(star->node);
  w.tick([=](double t, World& q) {
    q.flash = std::max(q.flash, 0.35 * flashAt(t, 0.72));
    double pulse = 1.0 + 0.06 * std::sin(4 * t);
    gold->scl = {pulse, pulse, pulse};
    bool split = t >= 0.72;
    gold->visible = !split;
    splash->visible = t > 0.7 && t < 1.35;
    double ss = track({{0.7, 0.0}, {0.85, 1.25}, {1.05, 1.0}}, t);
    splash->scl = {ss, ss, 1};
    double u = clamp((t - 0.72) / 0.45, 0, 1);
    double ease = u * u * (3 - 2 * u);
    b1->visible = split;
    b2->visible = split;
    b1->pos = {-19.8 + ease * 0.9, 1.5 + ease * 0.35, 0.5 + ease * 0.75};
    b2->pos = {-19.8 - ease * 0.9, 1.5 - ease * 0.1, 0.5 - ease * 0.75};
  });
  w.lateTick([=](double t, World& q) { star->show(flashAt(t, 0.72), {-19.8, 1.5, 0.5}, 0.55, q); });
  crowdBob(w, st, 0.6);
  def->live(w); keep->live(w);
  w.camera = cameraPath({{.t = 0, .p = {-16, 1.7, 4.6}, .look = vec3{-19.8, 1.4, 0.5}, .fov = 62, .creep = 0.08}});
  return st.w;
}

std::shared_ptr<World> slyPlanShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  Mat dark = surf("#1d2438", {.pattern = Pat::None, .rough = .7});
  N set = group();
  set->add(box({1.7, 1.05, 1.3}, {0, .52, 0}, wood, {.r = .03}));
  set->add(box({3.6, 2.3, .16}, {0, 1.95, -1.2}, dark, {.r = .03}));
  set->add(decal(boardTexB(), 3.4, 2.27, {0, 1.95, -1.1}, {.rough = .8, .emit = .12}));
  w.add(bake(set));
  auto coach = addP(w, "bar_coach", {-2.4, 0, 0.5}, 0.6, 0.4);
  coach->key({.t = 0, .dur = 0, .face = "grin", .pose = "point", .yaw = 0.35}).blink({0.9});
  w.tick([=](double t, World& q) {
    q.lamps[st.evIdx] = Lamp{{0, 2.2, -0.9}, hex("#3aff7a"), 1.2 + 0.5 * std::sin(6 * t), 9};
  });
  crowdBob(w, st, 0.5);
  coach->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {0.2, 2.1, 3.6}, .look = vec3{0, 1.9, -1.2}, .fov = 60},
      {.t = 1.15, .p = {0.2, 2.1, 5.2}, .look = vec3{0, 1.8, -1.2}, .fov = 60, .move = 0.5, .ease = "soft", .creep = 0.04}});
  return st.w;
}

std::shared_ptr<World> jumpFourTwoShot() {
  St st = stadium({.hs = "2", .as = "2", .hs2 = "4", .as2 = "2", .win = true});
  World& w = *st.w;
  auto p1 = addP(w, "bar_out1", {-3.8, 0, -2.4}, 0.3, 0.4);
  auto cap = addP(w, "bar_cap", {-1.2, 0, -0.8}, 0.25, 0.4);
  p1->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"});
  cap->key({.t = 0, .dur = 0, .face = "stern", .pose = "hipsHands"}).blink({0.7});
  flipBoards(w, st, 0.45);
  w.tick([=](double t, World& q) {
    if (!st.winPlane) return;
    double sc = track({{0.45, 0.0}, {0.7, 1.25}, {0.9, 1.0}}, t);
    st.winPlane->scl = {sc, sc, 1};
  });
  crowdBob(w, st, 1.4, 0.5, 0.2);
  p1->live(w); cap->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {0.2, 4.8, -6.5}, .look = vec3{0, 8.2, -18.5}, .fov = 68},
      {.t = 1.0, .p = {0.2, 5.2, -8}, .look = vec3{0, 7.8, -18.5}, .fov = 66, .move = 0.5, .ease = "soft", .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> grenadaIdeaShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  N set = group();
  set->add(box({3.4, .12, .8}, {5.15, .5, 7.5}, wood, {.r = .02}));
  for (double dx : {-1.5, 1.5}) set->add(box({.1, .44, .7}, {5.15 + dx, .22, 7.5}, wood));
  w.add(bake(set));
  auto s1 = addP(w, "gre_out1", {4.4, .56, 7.5}, -0.35, 0.3, true);
  auto s2 = addP(w, "gre_out2", {5.9, .56, 7.5}, -0.3, 0.3, true);
  s1->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "driveFront"});
  s2->key({.t = 0, .dur = 0, .face = "notice", .pose = "driveFront"}).blink({0.8});
  auto coach = addP(w, "gre_coach", {7.3, 0, 7.2}, -0.4, 0.4);
  coach->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "pockets"})
        .key({.t = 0.5, .dur = 0.08, .face = "surprised", .pop = 1})
        .key({.t = 1.1, .dur = 0.14, .face = "happy", .pose = "point", .yaw = -0.5, .talk = "shout"})
        .key({.t = 1.8, .dur = 0.12, .talk = "off"});
  N bulb = orbNode({7.3, 2.42, 7.2}, "#ffe95e", 0.16);
  bulb->visible = false;
  w.add(bulb);
  auto star = std::make_shared<Star>(7, true, "#fff2c8");
  w.add(star->node);
  w.tick([=](double t, World& q) { bulb->visible = t > 0.55; });
  w.lateTick([=](double t, World& q) { star->show(flashAt(t, 0.58), {7.3, 2.42, 7.2}, 0.4, q); });
  crowdBob(w, st, 0.7);
  s1->live(w); s2->live(w); coach->live(w);
  w.camera = cameraPath({{.t = 0, .p = {5.9, 1.6, 12.8}, .look = vec3{5.9, 1.25, 7.3}, .fov = 60, .creep = 0.06}});
  return st.w;
}

std::shared_ptr<World> splitRunShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  N ball = ballNode();
  ball->pos = {0, 0.11, 0};
  w.add(ball);
  auto g1 = addP(w, "gre_stk", {-1, 0, 2.5}, -1.49, 0.35);
  auto g2 = addP(w, "gre_out1", {-2, 0, -2.5}, -1.42, 0.35);
  auto g3 = addP(w, "gre_out2", {2, 0, -2.5}, 1.67, 0.35);
  auto g4 = addP(w, "gre_keep", {3, 0, 2.5}, 1.6, 0.35);
  auto b1 = addP(w, "bar_out1", {-1.5, 0, 0}, -1.57, 0.35);
  auto b2 = addP(w, "bar_out2", {1.5, 0, 0.5}, 1.57, 0.35);
  g1->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"}).key({.t = 0.05, .dur = 1.2, .ease = "linear", .at = vec3{-10, 0, 3.5}, .walk = 1});
  g2->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"}).key({.t = 0.05, .dur = 1.25, .ease = "linear", .at = vec3{-9, 0, -3.5}, .walk = 1});
  g3->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.05, .dur = 1.2, .ease = "linear", .at = vec3{10, 0, -3.5}, .walk = 1});
  g4->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.05, .dur = 1.25, .ease = "linear", .at = vec3{11, 0, 3.5}, .walk = 1});
  b1->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"});
  b2->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"});
  crowdBob(w, st, 1.0);
  g1->live(w); g2->live(w); g3->live(w); g4->live(w); b1->live(w); b2->live(w);
  w.camera = [=](double t, Camera& c) {
    double u = clamp(t / 1.25, 0.0, 1.0);
    double s = u * u * (3 - 2 * u);
    c.pos = {1.0 - 1.0 * s, 5.6 + 4.4 * s, 7.6 + 4.4 * s};
    c.lookAt({0.8 - 0.8 * s, 0.7 - 0.2 * s, 0});
    c.fov = 68 + 6 * s;
  };
  return st.w;
}

std::shared_ptr<World> comicSaveShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  auto stk = addP(w, "gre_stk", {17.0, 0, 2.6}, 1.35, 0.4);
  auto def = addP(w, "bar_out2", {19.0, 0, 2.0}, -1.4, 0.4);
  auto keep = addP(w, "gre_keep", {19.4, 0, -1.2}, -1.3, 0.4);
  N ball = ballNode();
  ball->pos = {17.2, 0.11, 1.8};
  w.add(ball);
  stk->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"}).key({.t = 0.55, .dur = 0.1, .pose = "stepIn", .lean = 5});
  def->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.68, .dur = 0.1, .face = "shock", .pose = "star", .lean = -10, .pop = 1});
  keep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.8, .dur = 0.12, .face = "shock"}).blink({0.4});
  w.tick([=](double t, World& q) {
    if (t < 0.57) { ball->pos = vec3{17.2, 0.11, 1.8}; return; }
    if (t < 0.82) {
      double u = (t - 0.57) / 0.25;
      vec3 p = mix(vec3{17.2, 0.11, 1.8}, vec3{19.9, 0.8, 1.2}, u);
      p.y += 0.5 * 4 * u * (1 - u);
      ball->pos = p;
      return;
    }
    double u = clamp((t - 0.82) / 0.43, 0, 1);
    vec3 p = mix(vec3{19.9, 0.8, 1.2}, vec3{16.2, 0.11, 4.2}, u);
    p.y += 1.0 * 4 * u * (1 - u);
    if (u >= 1) p.y = 0.11;
    ball->pos = p;
  });
  crowdBob(w, st, 0.9, 0.85, 0.15);
  stk->live(w); def->live(w); keep->live(w);
  w.camera = cameraPath({{.t = 0, .p = {15.0, 1.0, 5.0}, .look = vec3{18.0, 1.3, 1.2}, .fov = 66, .creep = 0.05}});
  return st.w;
}

std::shared_ptr<World> bothGoalsShot() {
  St st = stadium({.hs = "2", .as = "2"});
  World& w = *st.w;
  N ball = ballNode();
  ball->pos = {0.11, 0.11, 0};
  w.add(ball);
  const char* defNames[] = {"bar_def", "bar_cap", "bar_out1", "bar_out2", "bar_keep"};
  const double dz[] = {-3.2, -1.6, 0, 1.6, 3.2};
  const char* defFaces[] = {"stern", "stern", "nervous", "stern", "notice"};
  for (int i = 0; i < 5; i++) {
    auto a = addP(w, defNames[i], {-7, 0, dz[i]}, 1.57, 0.3);
    a->key({.t = 0, .dur = 0, .face = defFaces[i], .pose = i == 2 ? "brace" : "relaxed"});
    a->key({.t = 0.8, .dur = 0.2, .tilt = 2});
    a->blink({0.4 + i * 0.13});
    a->live(w);
  }
  for (int i = 0; i < 5; i++) {
    auto a = addP(w, defNames[i], {8, 0, dz[i] + 0.6}, -1.57, 0.3);
    a->key({.t = 0, .dur = 0, .face = "stern", .pose = i % 2 ? "hipsHands" : "relaxed"});
    a->blink({0.5 + i * 0.11});
    a->live(w);
  }
  auto g1 = addP(w, "gre_out1", {-0.5, 0, -1.5}, 0.2, 0.4);
  auto g2 = addP(w, "gre_stk", {1.8, 0, 0.8}, 0.4, 0.4);
  g1->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed"}).key({.t = 0.7, .dur = 0.2, .yaw = 0.4});
  g2->key({.t = 0, .dur = 0, .face = "dazed", .pose = "relaxed"}).blink({0.6});
  crowdBob(w, st, 0.8);
  g1->live(w); g2->live(w);
  w.camera = cameraPath({{.t = 0, .p = {21, 8, 2}, .look = vec3{0.5, 0.9, 0.2}, .roll = 0.02, .fov = 52, .creep = 0.3}});
  return st.w;
}

std::shared_ptr<World> finaleLoopShot() {
  St st = stadium({.hs = "2", .as = "2", .hs2 = "4", .as2 = "2", .win = true});
  World& w = *st.w;
  auto shk = addP(w, "bar_out1", {-2.8, 0, 0.5}, 1.2, 0.4);
  auto cap = addP(w, "bar_cap", {0.6, 0, 1.8}, 0.3, 0.45);
  auto p2 = addP(w, "bar_out2", {3.0, 0, 0.8}, 0.35, 0.45);
  auto def = addP(w, "bar_def", {-0.4, 0, 2.8}, 0.2, 0.45);
  auto g1 = addP(w, "gre_stk", {6.2, 0, -2.4}, -0.4, 0.4);
  auto g2 = addP(w, "gre_out1", {7.6, 0, -1.0}, -0.5, 0.4);
  N ball = ballNode();
  ball->pos = {-1.6, 0.11, 0.4};
  w.add(ball);
  shk->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"}).key({.t = 0.12, .dur = 0.1, .pose = "stepIn", .lean = 5});
  cap->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.7, .dur = 0.12, .face = "happy", .pose = "star", .pop = 0.9});
  p2->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.8, .dur = 0.12, .face = "laugh", .pose = "wave", .pop = 0.6});
  def->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"}).key({.t = 0.75, .dur = 0.12, .face = "happy", .pose = "armsUp", .pop = 0.8});
  g1->key({.t = 0, .dur = 0, .face = "sad", .pose = "slump"});
  g2->key({.t = 0, .dur = 0, .face = "sad", .pose = "slump"}).blink({0.9});
  // opening tableau, identical to defenderKick at t = 0 (the loop seam)
  auto tDef = addP(w, "bar_def", {-18.4, 0, 1.3}, -2.5, 0.35);
  auto tKeep = addP(w, "bar_keep", {-19.3, 0, -1.4}, 0.5, 0.4);
  N tBall = ballNode();
  tBall->pos = {-18.0, 0.11, 1.0};
  w.add(tBall);
  tDef->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.3, 0}});
  tKeep->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed"});
  flyBall(w, ball, {-1.6, 0.11, 0.4}, {21.3, 0.7, -1.5}, 0.14, 0.52, 0.6);
  shakeNets(w, st, 0.52, 0.1);
  auto star = std::make_shared<Star>(8, true, "#fff2c8");
  w.add(star->node);
  w.lateTick([=](double t, World& q) { star->show(flashAt(t, 0.52), {21.2, 0.8, -1.5}, 0.7, q); });
  flipBoards(w, st, 1.0);
  w.tick([=](double t, World& q) {
    q.flash = std::max(q.flash, clamp(1 - t * 3, 0, 1) * 0.45);
    if (st.winPlane) {
      double sc = track({{1.0, 0.0}, {1.25, 1.25}, {1.45, 1.0}}, t);
      st.winPlane->scl = {sc, sc, 1};
    }
  });
  // confetti
  std::vector<N> conf;
  const std::vector<std::string> ccols = {"#1f57c3", "#f7c948", "#cf1f2e", "#1e9e4f", "#f0e6c8"};
  for (int i = 0; i < 14; i++) {
    N cf = mesh(planeGeo(.09, .09), surf(ccols[i % ccols.size()], {.pattern = Pat::None, .rough = .8, .side = Side::Double, .key = "conf" + std::to_string(i % 5)}), {1.2 + (i % 5 - 2) * 0.6, 5.5, 1.2 + ((i * 7) % 5 - 2) * 0.5});
    cf->cast = false;
    cf->visible = false;
    w.add(cf);
    conf.push_back(cf);
  }
  w.tick([=](double t, World& q) {
    for (int i = 0; i < 14; i++) {
      N cf = conf[i];
      cf->visible = t > 0.6;
      double u = std::fmod(t * 0.55 + i * 0.137, 1.0);
      cf->pos.y = 5.5 * (1 - u) + 0.15;
      cf->rot = quat::axis({0, 0, 1}, u * 9 + i);
      cf->pos.x = 1.2 + (i % 5 - 2) * 0.6 + 0.3 * std::sin(u * 7 + i);
    }
  });
  crowdBob(w, st, 2.2, 0.6, 0.3);
  shk->live(w); cap->live(w); p2->live(w); def->live(w); g1->live(w); g2->live(w); tDef->live(w); tKeep->live(w);
  w.camera = cameraPath({
      {.t = 0, .p = {-2, 2.2, 10}, .look = vec3{0, 1.3, 0}, .fov = 68},
      {.t = 0.9, .p = {1.5, 2.4, 9}, .look = vec3{0, 4.0, -10}, .fov = 70, .move = 0.8, .ease = "soft"},
      {.t = 2.35, .p = {-14.2, 1.05, 5.4}, .look = vec3{-18.4, 1.05, 0.8}, .fov = 62, .move = 0.05, .ease = "snap"}});
  return st.w;
}

}  // namespace

RK_SCENE(barbados) {
  return joinShots({
      {"defenderKick", D_s1, defenderKickShot},
      {"qualifiedFlash", D_s2, qualifiedFlashShot},
      {"standsFlyover", D_s3, standsFlyoverShot},
      {"lineup", D_s4, lineupShot},
      {"needTwo", D_s5, needTwoShot},
      {"tacticsBoard", D_s6, tacticsBoardShot},
      {"scoreTwoNil", D_s7, scoreTwoNilShot},
      {"grenadaStrike", D_s8, grenadaStrikeShot},
      {"flipTwoOne", D_s9, flipTwoOneShot},
      {"standsShock", D_s10, standsShockShot},
      {"backPasses", D_s11, backPassesShot},
      {"minute87", D_s12, minute87Shot},
      {"slowOwnGoal", D_s13, slowOwnGoalShot},
      {"flipTwoTwo", D_s14, flipTwoTwoShot},
      {"captainFury", D_s15, captainFuryShot},
      {"freezeQuestion", D_s16, freezeQuestionShot},
      {"orbitArrows", D_s17, orbitArrowsShot},
      {"rulesBook", D_s18, rulesBookShot},
      {"goldenBall", D_s19, goldenBallShot},
      {"oneBecomesTwo", D_s20, oneBecomesTwoShot},
      {"slyPlan", D_s21, slyPlanShot},
      {"jumpFourTwo", D_s22, jumpFourTwoShot},
      {"grenadaIdea", D_s23, grenadaIdeaShot},
      {"splitRun", D_s24, splitRunShot},
      {"comicSave", D_s25, comicSaveShot},
      {"bothGoals", D_s26, bothGoalsShot},
      {"finaleLoop", D_s27, finaleLoopShot},
  });
}
