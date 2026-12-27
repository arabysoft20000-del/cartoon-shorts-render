// The character library: 100 ready-made people (pilots, doctors, cooks, pirates, grandparents, kids...).
// Every one is plain data on top of the house figure: hair grown on the head ball, a small clothes drawing, headwear and a skirt that hang off two extra hooks in Cast.
#include <initializer_list>
#include "people_int.h"

namespace rk::people {
namespace {

// ------------------------------------------------------------------ colour helpers
static Rgba darken(Rgba c, double k) { return mixHex(c, Rgba("#0e0e18"), k); }
static Rgba lighten(Rgba c, double k) { return mixHex(c, Rgba("#fff8ea"), k); }
static double front(double yaw) { return clamp(yaw, -1.1, 1.1) * 46; }

struct HairCol { const char* col; const char* dark; const char* hi; };
static const HairCol HAIR_BLACK{"#2f2a35", "#15121b", "#4a4354"};
static const HairCol HAIR_DARK{"#3d2c26", "#1f1411", "#60473c"};
static const HairCol HAIR_BROWN{"#6b4428", "#3a2213", "#8f5f3c"};
static const HairCol HAIR_LBROWN{"#9a6a3f", "#5c3b20", "#c08c58"};
static const HairCol HAIR_AUBURN{"#a54a2a", "#5c2512", "#c96a3e"};
static const HairCol HAIR_RED{"#b5542f", "#6e2c16", "#d97b4d"};
static const HairCol HAIR_GREY{"#9b959e", "#5e5964", "#c2bcc7"};
static const HairCol HAIR_WHITE{"#dcd8de", "#a49dab", "#f4f0f5"};
static const HairCol HAIR_BEARD_DARK{"#3a2a24", "#1d1310", "#5a4238"};
static const HairCol HAIR_BEARD_BROWN{"#6b4326", "#3d2312", "#8f5e3a"};
static const HairCol HAIR_DGREY{"#55505c", "#32303a", "#777280"};
static const HairCol HAIR_GREYBROWN{"#6a6258", "#3c362f", "#8f8678"};

// ------------------------------------------------------------------ hair
enum class HS { Short, Side, Fringe, Bob, Long, Bun, Pony, Pigtails, Wild, Bald };

static Hair makeHair(HS st, const HairCol& col, double vol = 1) {
  Hair h; h.col = col.col; h.dark = col.dark; h.hi = col.hi;
  if (st == HS::Bald) return h;
  h.on = true;
  static const std::vector<P3> SHORT = {{-175, 58, 0}, {-140, 54, 0}, {-114, 46, 0}, {-96, 37, 0}, {-82, 27, 0}, {-73, 12, 0}, {-66, -14, 0}, {-58, -44, 0}, {-36, -61, 0}, {-8, -67, 0}, {22, -71, 0}, {44, -68, 0}, {58, -48, 0}, {66, -14, 0}, {73, 12, 0}, {82, 27, 0}, {96, 37, 0}, {114, 46, 0}, {140, 54, 0}, {175, 58, 0}};
  static const std::vector<P3> FRINGE = {{-175, 60, 0}, {-140, 56, 0}, {-112, 46, 0}, {-92, 34, 0}, {-84, 8, 0}, {-78, -16, 0}, {-68, -36, 1}, {-46, -42, 0}, {-24, -34, 1}, {-10, -44, 0}, {8, -36, 1}, {26, -44, 0}, {40, -34, 1}, {60, -42, 1}, {70, -38, 0}, {76, -10, 0}, {82, 20, 0}, {92, 38, 0}, {112, 48, 0}, {140, 56, 0}, {175, 60, 0}};
  static const std::vector<P3> BOBLINE = {{-175, 96, 0}, {-120, 96, 0}, {-84, 92, 0}, {-60, 84, 1}, {-56, 40, 0}, {-54, -6, 0}, {-50, -34, 1}, {-28, -40, 0}, {0, -37, 0}, {28, -41, 0}, {50, -34, 1}, {54, -6, 0}, {56, 40, 0}, {60, 84, 1}, {84, 92, 0}, {120, 96, 0}, {175, 96, 0}};
  h.line = SHORT; h.volume = 5 * vol; h.top = 6 * vol;
  if (st == HS::Short) {
    h.strands = {{{-80, -30, 0}, {-86, -8, 0}, {-88, 10, 0}}, {{80, -30, 0}, {86, -8, 0}, {88, 10, 0}}, {{-104, -52, 0}, {-112, -20, 0}, {-120, 14, 0}}, {{104, -52, 0}, {112, -20, 0}, {120, 14, 0}}};
  } else if (st == HS::Side) {
    h.volume = 5.5 * vol; h.top = 6.5 * vol;
    Lock q; q.sway = 1; q.p = {{-64, -52, 54, 1, 34}, {-74, -84, 56, 0, -10}, {-46, -114, 54, 0, 6}, {0, -130, 44, 0, 26}, {48, -128, 22, 0, 44}, {84, -112, -4, 1, 54}, {74, -102, 6, 0, 56}, {94, -92, -2, 1, 52}, {78, -76, 22, 0, 58}, {70, -52, 48, 1, 58}, {40, -63, 68, 0, 74}, {2, -64, 84, 0, 86}, {-34, -58, 78, 0, 64}};
    q.shine = {{-48, -88, 58, 0, 6}, {-14, -112, 48, 0, 22}, {30, -122, 28, 0, 40}, {54, -118, 14, 0, 46}, {22, -108, 40, 0, 44}, {-18, -96, 56, 0, 28}};
    q.strands = {{{-52, -62, 64, 0, 40}, {-20, -96, 58, 0, 30}, {38, -108, 34, 0, 46}}, {{-22, -64, 80, 0, 66}, {10, -90, 66, 0, 58}, {60, -96, 24, 0, 58}}};
    h.locks.push_back(q);
    h.strands = {{{-82, -28, 0}, {-88, -6, 0}, {-90, 12, 0}}, {{84, -28, 0}, {90, -6, 0}, {92, 12, 0}}};
  } else if (st == HS::Fringe) {
    h.line = FRINGE; h.volume = 6.5 * vol; h.top = 7 * vol;
    h.strands = {{{-74, -24, 0}, {-78, 0, 0}, {-80, 20, 0}}, {{78, -24, 0}, {82, 0, 0}, {84, 20, 0}}, {{-42, -58, 0}, {-40, -48, 0}}, {{-8, -60, 0}, {-8, -48, 0}}, {{28, -58, 0}, {28, -48, 0}}};
  } else if (st == HS::Bob || st == HS::Long || st == HS::Pony) {
    h.line = BOBLINE; h.volume = 8.5 * vol; h.top = 7 * vol;
    Lock b; b.behind = true;
    if (st == HS::Long) b.p = {{-100, -16, 0}, {-64, -60, -30}, {64, -60, -30}, {100, -16, 0}, {114, 40, -10}, {112, 96, -20, 1}, {100, 148, -26}, {50, 160, -46}, {0, 162, -52}, {-50, 160, -46}, {-100, 148, -26}, {-112, 96, -20, 1}, {-114, 40, -10}};
    else b.p = {{-100, -20, 0}, {-60, -60, -30}, {60, -60, -30}, {100, -20, 0}, {112, 46, -10}, {108, 92, -20, 1}, {60, 102, -50}, {0, 104, -60}, {-60, 102, -50}, {-108, 92, -20, 1}, {-112, 46, -10}};
    h.locks.push_back(b);
    if (st == HS::Pony) {
      Lock t; t.behind = true; t.sway = 1; t.p = {{16, -34, -58}, {54, -22, -50}, {80, 10, -40}, {86, 54, -28}, {72, 98, -20, 1}, {56, 86, -28}, {62, 48, -38}, {44, 8, -50}, {14, -14, -58}}; h.locks.push_back(t);
    }
    h.strands = {{{-38, -102, 0}, {-36, -70, 0}, {-34, -42, 0}}, {{-12, -104, 0}, {-10, -70, 0}, {-10, -42, 0}}, {{14, -104, 0}, {12, -70, 0}, {10, -42, 0}}, {{38, -100, 0}, {34, -70, 0}, {32, -44, 0}}, {{-78, -20, 0}, {-80, 30, 0}, {-78, 74, 0}}, {{78, -20, 0}, {80, 30, 0}, {78, 74, 0}}};
  } else if (st == HS::Bun) {
    h.volume = 6.5 * vol; h.top = 6.5 * vol;
    Lock b; b.behind = true; b.p = {{-30, -96, -8}, {-36, -122, -10}, {-18, -148, -8}, {8, -152, -6}, {30, -136, -6}, {36, -110, -6}, {20, -92, -8}}; h.locks.push_back(b);
    h.strands = {{{-76, -28, 0}, {-82, -6, 0}, {-84, 14, 0}}, {{76, -28, 0}, {80, -6, 0}, {80, 14, 0}}, {{-40, -60, 0}, {-38, -46, 0}}, {{0, -64, 0}, {0, -48, 0}}, {{36, -60, 0}, {34, -46, 0}}};
  } else if (st == HS::Pigtails) {
    h.line = FRINGE; h.volume = 6.5 * vol; h.top = 7 * vol;
    for (int s : {-1, 1}) {
      Lock t; t.sway = 1; t.p = {{s * 86.0, -30, 6}, {s * 112.0, -22, 2}, {s * 136.0, 4, 4}, {s * 146.0, 44, 10}, {s * 136.0, 86, 16, 1}, {s * 118.0, 96, 20, 1}, {s * 112.0, 66, 14}, {s * 116.0, 30, 8}, {s * 100.0, 0, 6}}; h.locks.push_back(t);
    }
  } else if (st == HS::Wild) {
    h.volume = 9 * vol; h.top = 10 * vol; h.bumps = 11; h.bump = 9.5 * vol;
    Lock a; a.sway = 1; a.p = {{-80, -50, 26}, {-108, -74, 24}, {-114, -100, 18, 1}, {-94, -100, 20}, {-74, -78, 24}};
    Lock b; b.sway = 1; b.p = {{80, -50, 26}, {108, -74, 24}, {114, -100, 18, 1}, {94, -100, 20}, {74, -78, 24}};
    Lock t; t.sway = 1; t.p = {{-28, -78, 40}, {-22, -114, 28}, {-2, -130, 16, 1}, {16, -110, 24}, {16, -82, 38}};
    h.locks = {a, b, t};
    h.strands = {{{-80, -20, 0}, {-88, 4, 0}, {-90, 20, 0}}, {{80, -20, 0}, {88, 4, 0}, {90, 20, 0}}};
  }
  return h;
}

// ------------------------------------------------------------------ facial hair (drawn over the face)
enum class Beard { None, Full, Goatee, Mutton, Stubble };
enum class Mo { None, Regular, Thick, Small, Handlebar };

static Pts proj(const std::vector<P3>& p, double yaw, double pitch) {
  Pts o; for (auto& q : p) { vec3 w = turnHead({q.x, q.y, q.z}, yaw, pitch); o.push_back({w.x, w.y, q.corner}); } return o;
}

static void sideTufts(Canvas& c, double yaw, double pitch, const HairCol& col, double size) {
  for (int s : {-1, 1}) {
    vec3 p = turnHead({s * 98.0, -6, 8}, yaw, pitch); if (p.z < -46) continue; double w = (0.55 + 0.45 * std::fabs(p.z) / 100) * size;
    at(c, {.x = p.x, .y = p.y, .sx = s * w, .sy = w}, [&] {
      Pts t{{-14, -30, 1}, {6, -36}, {16, -22}, {24, -8}, {17, 6}, {18, 22}, {4, 30}, {-10, 24, 1}, {-6, 4}, {-12, -10}};
      piece(c, [&] { curve(c, t); }, Rgba(col.col), Rgba(INK), 2.4, 3.4, {0.1, 0.95});
      line(c, {{-4, -20}, {8, -14}, {6, 2}}, Rgba(col.hi), 2.8); line(c, {{4, 4}, {8, 14}, {0, 22}}, Rgba(col.dark), 2.4);
    });
  }
}

static void drawMo(Canvas& c, double yaw, double pitch, const HairCol& col, Mo m, double size = 1) {
  vec3 p = onHead(0, 42, yaw, pitch); double k = clamp(p.z / 106, 0.2, 1.0) * size;
  at(c, {.x = p.x, .y = p.y, .sx = k, .sy = size}, [&] {
    for (int s : {-1, 1}) {
      if (m == Mo::Thick) {
        Pts q{{0, -8, 1}, {s * 18.0, -13}, {s * 38.0, -6}, {s * 50.0, 12, 1}, {s * 36.0, 19}, {s * 16.0, 13}, {s * 6.0, 6}, {0, 4, 1}};
        piece(c, [&] { curve(c, q); }, Rgba(col.col), Rgba(INK), 2.4, 3.0, {s * 0.12, 0.95});
        line(c, {{s * 12.0, -3}, {s * 26.0, -1}, {s * 40.0, 7}}, Rgba(col.hi), 2.8);
        line(c, {{s * 16.0, 8}, {s * 27.0, 11}}, Rgba(col.dark), 2.4);
      } else if (m == Mo::Small) {
        Pts q{{0, -4, 1}, {s * 12.0, -8}, {s * 25.0, -3}, {s * 33.0, 5, 1}, {s * 20.0, 10}, {s * 6.0, 7}, {0, 2, 1}};
        curve(c, q); paint(c, bothInk(Rgba(col.col), Rgba(INK), 3.4));
      } else if (m == Mo::Handlebar) {
        Pts q{{0, -7, 1}, {s * 16.0, -12}, {s * 34.0, -5}, {s * 46.0, 4}, {s * 58.0, -4, 1}, {s * 52.0, 10}, {s * 34.0, 14}, {s * 12.0, 8}, {0, 3, 1}};
        piece(c, [&] { curve(c, q); }, Rgba(col.col), Rgba(INK), 2.2, 2.8, {s * 0.1, 0.95});
        line(c, {{s * 14.0, -5}, {s * 32.0, 0}, {s * 46.0, 2}}, Rgba(col.hi), 2.4);
      } else {
        Pts q{{0, -7, 1}, {s * 16.0, -11}, {s * 34.0, -2}, {s * 44.0, 9, 1}, {s * 26.0, 13}, {s * 8.0, 9}, {0, 3, 1}};
        curve(c, q); paint(c, bothInk(Rgba(col.col), Rgba(INK), 3.6));
        line(c, {{s * 9.0, -2}, {s * 20.0, 0}, {s * 32.0, 6}}, Rgba(col.dark), 2.0);
      }
    }
  });
}

static void drawBeard(Canvas& c, double yaw, double pitch, const HairCol& col, Beard b) {
  const Rgba ink(INK);
  if (b == Beard::Full) {
    static const std::vector<P3> OUT = {{-84, 4, 16}, {-96, 42, 22}, {-88, 78, 32}, {-64, 104, 44}, {-30, 118, 56}, {0, 122, 60}, {30, 118, 56}, {64, 104, 44}, {88, 78, 32}, {96, 42, 22}, {84, 4, 16}, {70, 20, 52}, {72, 44, 56}, {60, 64, 60}, {40, 76, 70}, {20, 80, 78}, {0, 82, 82}, {-20, 80, 78}, {-40, 76, 70}, {-60, 64, 60}, {-72, 44, 56}, {-70, 20, 52}};
    Pts q = proj(OUT, yaw, pitch);
    piece(c, [&] { curve(c, q); }, Rgba(col.col), ink, 2.6, 4.0, {0.15, 0.97});
    // a little light on the near side, strands along the fall of the beard
    for (int s : {-1, 1}) for (int i = 0; i < 3; i++) {
      P3 a{s * (76.0 - i * 9), 30.0 + i * 14, 40}, e{s * (60.0 - i * 8), 66.0 + i * 12, 54}, m{s * (70.0 - i * 8), 48.0 + i * 13, 50};
      Pts t = proj({a, m, e}, yaw, pitch); penStroke(c, t, rgba(i == 0 ? Rgba(col.hi) : Rgba(col.dark), 0.75), i == 0 ? 3.0 : 2.4, 0.2);
    }
    Pts hi = proj({{-48, 112, 46}, {-18, 118, 56}, {16, 118, 56}}, yaw, pitch); penStroke(c, hi, rgba(Rgba(col.hi), 0.7), 3.2, 0.1);
  } else if (b == Beard::Goatee) {
    static const std::vector<P3> G = {{-28, 74, 76}, {-30, 94, 64}, {-16, 110, 60}, {0, 114, 62}, {16, 110, 60}, {30, 94, 64}, {28, 74, 76}, {16, 78, 82}, {0, 80, 86}, {-16, 78, 82}};
    Pts q = proj(G, yaw, pitch);
    piece(c, [&] { curve(c, q); }, Rgba(col.col), ink, 2.4, 3.4, {0.05, 0.97});
    Pts hi = proj({{-10, 88, 76}, {0, 98, 72}, {10, 104, 68}}, yaw, pitch); penStroke(c, hi, rgba(Rgba(col.hi), 0.7), 2.6, 0.2);
  } else if (b == Beard::Mutton) {
    for (int s : {-1, 1}) {
      static const std::vector<P3> M = {{82, 2, 14}, {96, 38, 22}, {92, 78, 34}, {72, 108, 48}, {44, 120, 60}, {30, 104, 66}, {42, 78, 64}, {58, 54, 54}, {68, 24, 44}};
      std::vector<P3> m; for (auto& p : M) m.push_back({s * p.x, p.y, p.z, p.corner});
      Pts q = proj(m, yaw, pitch);
      piece(c, [&] { curve(c, q); }, Rgba(col.col), ink, 2.4, 3.6, {s * 0.1, 0.97});
      Pts hi = proj({{s * 84.0, 20, 30}, {s * 86.0, 56, 36}, {s * 70.0, 90, 48}}, yaw, pitch); penStroke(c, hi, rgba(Rgba(col.hi), 0.7), 2.8, 0.2);
    }
  } else if (b == Beard::Stubble) {
    static const double ST[][2] = {{-62, 72}, {-52, 82}, {-38, 90}, {-22, 96}, {-6, 99}, {10, 99}, {26, 96}, {42, 90}, {56, 82}, {64, 72}, {-56, 64}, {-42, 74}, {-26, 80}, {-10, 84}, {8, 85}, {24, 80}, {40, 74}, {52, 64}, {-30, 92}, {-10, 96}, {12, 96}, {30, 92}, {-46, 58}, {46, 58}};
    for (auto& d : ST) { vec3 w = onHead(d[0], d[1], yaw, pitch, 106); if (w.z > 0) ell(c, w.x, w.y, 2.3, 2.3, 0, fillInk(rgba(Rgba(col.col), 0.72))); }
  }
}

static std::function<void(Canvas&, double, double)> facialFn(Beard b, Mo m, const HairCol& col, const HairCol& mcol) {
  return [b, m, col, mcol](Canvas& c, double yaw, double pitch) {
    if (b != Beard::None) drawBeard(c, yaw, pitch, col, b);
    if (m != Mo::None) drawMo(c, yaw, pitch, mcol, m, 1.0);
  };
}

// ------------------------------------------------------------------ skirts (drawn over the lower torso, below the waist)
static std::function<void(Canvas&, const Body&, double)> makeSkirt(const char* col, double len, const char* apron = "", double flare = 1.0) {
  std::string cc = col, ac = apron;
  return [cc, ac, len, flare](Canvas& c, const Body& b, double yaw) {
    const Rgba ink(INK), colr(cc); const bool hasApron = !ac.empty();
    const double h = b.h, wy = h * 0.60, x = clamp(yaw, -1.1, 1.1) * 20.0;
    const double ww = b.wb * 0.90, hw = (b.wb * 1.30 + (len > 140 ? 14 : 0)) * flare, hy = wy + len;
    Pts p{{x - ww, wy, 1}, {x + ww, wy, 1}, {x + ww + (hw - ww) * 0.14, wy + len * 0.34}, {x + hw, hy - 10}, {x + hw * 0.93, hy - 2}, {x + hw * 0.45, hy + 3}, {x, hy + 4}, {x - hw * 0.45, hy + 3}, {x - hw * 0.93, hy - 2}, {x - hw, hy - 10}, {x - ww - (hw - ww) * 0.14, wy + len * 0.34}};
    auto shape = [&] { curve(c, p); };
    piece(c, shape, colr, ink, 2.4, 4.6, {0.05, 0.98});
    shape(); { Gradient g = c.createLinearGradient(-hw, wy, hw, hy); g.addColorStop(0, "rgba(255,248,232,.22)").addColorStop(0.42, "rgba(255,255,255,0)"); g.addColorStop(1, "rgba(18,18,42,.32)"); c.fillStyle(Paint(g)); c.fill(); }
    // folds
    for (double u : {-0.42, 0.36}) { penStroke(c, {{x + u * ww, wy + 14}, {x + u * (ww + hw) * 0.5, (wy + hy) * 0.52}, {x + u * hw * 0.9, hy - 12}}, rgba(darken(colr, 0.35), 0.55), len > 130 ? 3.4 : 2.8, 0.25); }
    penStroke(c, {{x - hw * 0.78, hy - 24}, {x - hw * 0.80, hy - 60}, {x - ww * 0.82, wy + 26}}, rgba(lighten(colr, 0.5), 0.35), 3.2, 0.2);
    if (hasApron) {
      Rgba acol(ac);
      Pts ap{{x - 38, wy - 4, 1}, {x + 38, wy - 4, 1}, {x + 64, hy - 11}, {x + 54, hy - 4}, {x, hy + 1}, {x - 54, hy - 4}, {x - 64, hy - 11}};
      piece(c, [&] { curve(c, ap); }, acol, ink, 1.8, 3.0, {0.05, 0.98});
      double py = hy - len * 0.40, ph = len * 0.22;
      c.beginPath(); c.roundRect(x - 24, py, 48, ph, 4); paint(c, bothInk(mixHex(acol, colr, 0.03), darken(acol, 0.42), 2.2));
      line(c, {{x - 24, py + 7}, {x + 24, py + 7}}, darken(acol, 0.4), 2.0, false);
    }
  };
}

// ------------------------------------------------------------------ headwear
enum class HK { None, Peaked, Baseball, Beanie, Hard, Helmet, WideBrim, Flat, Beret, Bandana, Toque, Scarf, Headband };
struct HatSpec {
  HK kind = HK::None;
  const char* a = "#24345c";   // crown / body
  const char* b = "";          // band, or dots on cloth
  const char* c = "#e2b957";   // badge / metal
  const char* d = "";          // visor / brim
  double crownH = 64, brimW = 162, size = 1;
  bool ridge = true, straw = false, pinched = false, dots = false, badge = true, ribbed = false;
};
static HatSpec peaked(const char* crown, const char* band, const char* badgeCol, const char* visor, bool showBadge = true) {
  HatSpec h; h.kind = HK::Peaked; h.a = crown; h.b = band; h.c = badgeCol; h.d = visor; h.badge = showBadge; return h;
}
static HatSpec baseball(const char* col, const char* visor = "") { HatSpec h; h.kind = HK::Baseball; h.a = col; h.d = visor; return h; }
static HatSpec beanie(const char* col, const char* band = "", bool ribbed = false) { HatSpec h; h.kind = HK::Beanie; h.a = col; h.b = band; h.ribbed = ribbed; return h; }
static HatSpec hardhat(const char* col, const char* brim = "", bool ridge = true) { HatSpec h; h.kind = HK::Hard; h.a = col; h.d = brim; h.ridge = ridge; return h; }
static HatSpec helmet(const char* col) { HatSpec h; h.kind = HK::Helmet; h.a = col; return h; }
static HatSpec wideBrim(const char* crown, const char* brim, const char* band, double crownH = 64, double brimW = 162, bool pinched = false, bool straw = false) {
  HatSpec h; h.kind = HK::WideBrim; h.a = crown; h.d = brim; h.b = band; h.crownH = crownH; h.brimW = brimW; h.pinched = pinched; h.straw = straw; return h;
}
static HatSpec flatcap(const char* col) { HatSpec h; h.kind = HK::Flat; h.a = col; return h; }
static HatSpec beret(const char* col) { HatSpec h; h.kind = HK::Beret; h.a = col; return h; }
static HatSpec bandana(const char* col, const char* dotsCol = "#f4eef0") { HatSpec h; h.kind = HK::Bandana; h.a = col; h.b = dotsCol; h.dots = true; return h; }
static HatSpec toque() { HatSpec h; h.kind = HK::Toque; h.a = "#f3f1ea"; return h; }
static HatSpec headscarf(const char* col, const char* dotsCol = "#f4eef0") { HatSpec h; h.kind = HK::Scarf; h.a = col; h.b = dotsCol; h.dots = true; return h; }
static HatSpec headband(const char* col) { HatSpec h; h.kind = HK::Headband; h.a = col; return h; }

static void hatGrad(Canvas& c, const std::function<void()>& shape, double x0, double y0, double x1, double y1, double lightA = 0.30, double darkA = 0.36) {
  shape(); Gradient g = c.createLinearGradient(x0, y0, x1, y1);
  g.addColorStop(0, rgba(Rgba("#fff8e8"), lightA)).addColorStop(0.42, "rgba(255,255,255,0)").addColorStop(1, rgba(Rgba("#101026"), darkA));
  c.fillStyle(Paint(g)); c.fill();
}

static std::function<void(Canvas&, double, double, const Light&)> makeHat(const HatSpec& s) {
  return [s](Canvas& c, double yaw, double pitch, const Light& L) {
    (void)pitch; (void)L;
    const Rgba ink(INK), A(s.a), C(s.c);
    const double x0 = yaw * 7.0;
    if (s.kind == HK::Peaked) {
      const Rgba Bc(s.b[0] ? s.b : darken(A, 0.24)), Dc(s.d[0] ? s.d : darken(A, 0.36));
      const double bx = x0 * 0.5;
      auto crown = [&] { curve(c, {{bx - 104, -48}, {bx - 108, -86}, {bx - 92, -114}, {bx - 66, -130, 1}, {bx + 66, -130, 1}, {bx + 92, -114}, {bx + 108, -86}, {bx + 104, -48}, {bx, -40}}); };
      crown(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, crown, bx - 106, -132, bx + 106, -36);
      penStroke(c, {{bx - 90, -112}, {bx - 62, -126}, {bx, -128}}, rgba(lighten(A, 0.55), 0.6), 4.2, 0.3);
      auto band = [&] { curve(c, {{bx - 105, -72}, {bx - 52, -64}, {bx, -62}, {bx + 52, -64}, {bx + 105, -72}, {bx + 104, -46}, {bx, -36}, {bx - 104, -46}}); };
      band(); paint(c, bothInk(darken(Bc, 0.12), ink, 3.2));
      penStroke(c, {{bx - 96, -66}, {bx, -56}, {bx + 96, -66}}, rgba(lighten(Bc, 0.42), 0.55), 2.2, 0.2);
      if (s.badge) {
        double gx = x0 * 0.9, gy = -58;
        ell(c, gx, gy, 12, 14, 0, bothInk(C, ink, 3.0)); ell(c, gx, gy, 6.2, 7.2, 0, fillInk(Rgba("#fff2c2")));
        line(c, {{gx - 15, gy + 2}, {gx - 27, gy + 6}}, C, 4.0, false); line(c, {{gx + 15, gy + 2}, {gx + 27, gy + 6}}, C, 4.0, false);
      } else {
        penStroke(c, {{bx - 80, -60}, {bx, -50}, {bx + 80, -60}}, rgba(C, 0.6), 2.2, 0.2);
      }
      const double vx = yaw * 18.0;
      auto visor = [&] { curve(c, {{vx - 76, -50, 1}, {vx - 46, -34}, {vx, -27}, {vx + 46, -34}, {vx + 76, -50, 1}, {vx + 40, -44}, {vx, -40}, {vx - 40, -44}}); };
      visor(); paint(c, bothInk(Dc, ink, 4.6));
      visor(); { Gradient g = c.createLinearGradient(vx - 60, -50, vx + 60, -26); g.addColorStop(0, rgba(lighten(Dc, 0.5), 0.6)).addColorStop(0.5, rgba(lighten(Dc, 0.2), 0.05)).addColorStop(1, "rgba(0,0,0,.25)"); c.fillStyle(Paint(g)); c.fill(); }
      penStroke(c, {{vx - 50, -43}, {vx, -35}, {vx + 50, -43}}, rgba(lighten(Dc, 0.55), 0.6), 2.4, 0.25);
    } else if (s.kind == HK::Baseball) {
      const double bx = yaw * 6.0;
      auto dome = [&] { curve(c, {{bx - 100, -44}, {bx - 102, -80}, {bx - 86, -114}, {bx - 52, -132}, {bx, -138}, {bx + 52, -132}, {bx + 86, -114}, {bx + 102, -80}, {bx + 100, -44}, {bx, -36}}); };
      dome(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, dome, bx - 102, -140, bx + 102, -34);
      for (double u : {-56.0, 0.0, 56.0}) penStroke(c, {{bx + u * 0.25, -136}, {bx + u * 0.8, -92}, {bx + u, -46}}, rgba(darken(A, 0.32), 0.7), 2.6, 0.3);
      ell(c, bx, -138, 6, 6, 0, bothInk(lighten(A, 0.14), ink, 2.6));
      const double vx = yaw * 20.0;
      auto visor = [&] { curve(c, {{vx - 78, -48, 1}, {vx - 52, -28}, {vx, -20}, {vx + 52, -28}, {vx + 78, -48, 1}, {vx + 38, -42}, {vx, -38}, {vx - 38, -42}}); };
      const Rgba Dc(s.d[0] ? s.d : darken(A, 0.3));
      visor(); paint(c, bothInk(Dc, ink, 4.6));
      visor(); { Gradient g = c.createLinearGradient(vx - 60, -48, vx + 60, -20); g.addColorStop(0, rgba(lighten(Dc, 0.5), 0.55)).addColorStop(0.5, rgba(lighten(Dc, 0.2), 0.04)).addColorStop(1, "rgba(0,0,0,.24)"); c.fillStyle(Paint(g)); c.fill(); }
      penStroke(c, {{vx - 52, -42}, {vx, -33}, {vx + 52, -42}}, rgba(lighten(Dc, 0.55), 0.55), 2.4, 0.25);
    } else if (s.kind == HK::Beanie) {
      const double bx = yaw * 6.0;
      auto dome = [&] { curve(c, {{bx - 98, -36}, {bx - 102, -78}, {bx - 86, -112}, {bx - 58, -134}, {bx, -142}, {bx + 58, -134}, {bx + 86, -112}, {bx + 102, -78}, {bx + 98, -36}, {bx, -28}}); };
      dome(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, dome, bx - 100, -142, bx + 100, -28);
      for (int i = -4; i <= 4; i++) { double u = bx + i * 21; penStroke(c, {{u * 0.92, -138 + std::fabs(i) * 3.4}, {u, -96}, {u * 1.02, -64}}, rgba(darken(A, 0.32), 0.55), 2.4, 0.25); }
      Rgba bc = s.b[0] ? Rgba(s.b) : darken(A, 0.13);
      auto band = [&] { curve(c, {{bx - 102, -68}, {bx - 60, -76}, {bx, -79}, {bx + 60, -76}, {bx + 102, -68}, {bx + 100, -36}, {bx + 60, -28}, {bx, -25}, {bx - 60, -28}, {bx - 100, -36}}); };
      band(); paint(c, bothInk(bc, ink, 4.2)); hatGrad(c, band, bx - 102, -78, bx + 102, -26, 0.22, 0.28);
      for (int i = -4; i <= 4; i++) { double u = bx + i * 21; line(c, {{u, -73 + std::fabs(i) * 1.3}, {u, -30}}, rgba(darken(bc, 0.3), 0.55), 2.2, false); }
      if (s.ribbed) for (int i = -4; i <= 4; i++) { double u = bx + i * 19; penStroke(c, {{u * 0.9, -136 + std::fabs(i) * 3.4}, {u * 0.97, -106}, {u, -82}}, rgba(darken(A, 0.42), 0.75), 3.0, 0.25); penStroke(c, {{u * 0.9 + 4, -134 + std::fabs(i) * 3.4}, {u * 0.97 + 4, -104}}, rgba(lighten(A, 0.4), 0.5), 2.0, 0.2); }
    } else if (s.kind == HK::Hard || s.kind == HK::Helmet) {
      const bool helm = s.kind == HK::Helmet;
      const double cx = x0 * 0.5, rx = helm ? 112 : 124, ry = helm ? 19 : 22, yb = helm ? -60 : -54;
      Rgba brimC = s.d[0] ? Rgba(s.d) : darken(A, 0.1);
      ell(c, cx, yb + 4, rx, ry, 0, bothInk(brimC, ink, 5.4));
      ell(c, cx, yb + 1, rx - 4, ry - 3.5, 0, fillInk(lighten(brimC, 0.06)));
      auto dome = [&] { curve(c, helm ? Pts{{cx - 102, -46}, {cx - 104, -86}, {cx - 84, -120}, {cx - 44, -142}, {cx, -148}, {cx + 44, -142}, {cx + 84, -120}, {cx + 104, -86}, {cx + 102, -46}, {cx, -36}} : Pts{{cx - 96, -46}, {cx - 98, -88}, {cx - 82, -122}, {cx - 46, -142}, {cx, -146}, {cx + 46, -142}, {cx + 82, -122}, {cx + 98, -88}, {cx + 96, -46}, {cx, -36}}); };
      dome(); paint(c, bothInk(A, ink, 5.4)); hatGrad(c, dome, cx - 100, -148, cx + 100, -36);
      if (s.ridge && !helm) {
        auto ridge = [&] { curve(c, {{cx - 15, -144}, {cx - 10, -100}, {cx - 9, -48}, {cx + 9, -48}, {cx + 10, -100}, {cx + 15, -144}}); };
        ridge(); paint(c, bothInk(lighten(A, 0.12), darken(A, 0.42), 2.6));
        penStroke(c, {{cx - 58, -128}, {cx - 80, -92}, {cx - 84, -60}}, rgba(darken(A, 0.35), 0.7), 2.8, 0.25);
        penStroke(c, {{cx + 58, -128}, {cx + 80, -92}, {cx + 84, -60}}, rgba(darken(A, 0.35), 0.7), 2.8, 0.25);
      }
      penStroke(c, {{cx - 70, -116}, {cx - 40, -135}, {cx, -141}}, rgba("#fff8e6", 0.35), 5.0, 0.25);
      // front lip of the brim over the base of the crown
      Pts lip; for (int i = 0; i <= 20; i++) { double a = PI * i / 20; lip.push_back({cx - std::cos(a) * rx, yb + 4 + std::sin(a) * ry}); }
      penStroke(c, lip, ink, 4.4, 0.6);
      Pts lip2; for (int i = 2; i <= 12; i++) { double a = PI * i / 20; lip2.push_back({cx - std::cos(a) * (rx - 14), yb + 2 + std::sin(a) * (ry - 6)}); }
      penStroke(c, lip2, rgba(lighten(brimC, 0.5), 0.55), 2.6, 0.2);
    } else if (s.kind == HK::WideBrim) {
      const double cx = x0 * 0.7 + yaw * 6, yb = -72, rx = s.brimW, ry = rx * 0.23;
      Rgba brimC = s.d[0] ? Rgba(s.d) : A, bandC = s.b[0] ? Rgba(s.b) : darken(A, 0.18);
      auto brim = [&] { c.beginPath(); c.ellipse(cx, yb + 5, rx, ry, 0, 0, 2 * PI); };
      brim(); paint(c, bothInk(brimC, ink, 5.6));
      brim(); clipped(c, [&] {
        Gradient g = c.createLinearGradient(cx - rx, yb - ry, cx + rx, yb + ry); g.addColorStop(0, "rgba(255,250,235,.34)").addColorStop(0.5, "rgba(255,255,255,.03)").addColorStop(1, "rgba(18,18,40,.34)");
        c.fillStyle(Paint(g)); c.fillRect(cx - rx, yb - ry, rx * 2, ry * 2 + 12);
        if (s.straw) for (double q : {0.92, 0.78, 0.63, 0.48, 0.33}) { c.beginPath(); c.ellipse(cx, yb + 5, (rx - 4) * q, (ry - 3) * q, 0, 0, 2 * PI); c.strokeStyle(rgba(darken(brimC, 0.35), 0.45)); c.lineWidth(2.2); c.stroke(); }
      });
      const double topY = yb - s.crownH;
      auto crown = [&] {
        if (s.pinched) curve(c, {{cx - 66, yb + 6}, {cx - 72, yb - s.crownH * 0.42}, {cx - 62, yb - s.crownH * 0.86}, {cx - 44, topY, 1}, {cx - 18, topY - 3}, {cx - 5, topY + 8}, {cx + 5, topY + 8}, {cx + 18, topY - 3}, {cx + 44, topY, 1}, {cx + 62, yb - s.crownH * 0.86}, {cx + 72, yb - s.crownH * 0.42}, {cx + 66, yb + 6}, {cx, yb + 12}});
        else curve(c, {{cx - 66, yb + 6}, {cx - 72, yb - s.crownH * 0.42}, {cx - 62, yb - s.crownH * 0.86}, {cx - 44, topY, 1}, {cx - 20, topY - 5}, {cx, topY - 6}, {cx + 20, topY - 5}, {cx + 44, topY, 1}, {cx + 62, yb - s.crownH * 0.86}, {cx + 72, yb - s.crownH * 0.42}, {cx + 66, yb + 6}, {cx, yb + 12}});
      };
      crown(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, crown, cx - 70, topY - 8, cx + 70, yb + 10);
      if (s.straw) for (double q : {0.30, 0.55}) { Pts ln; for (int i = 0; i <= 10; i++) { double u = lerp(-1, 1, i / 10.0), wq = 64 + q * 6; ln.push_back({cx + u * wq, yb - s.crownH * q - 3 + 3.5 * u * u}); } penStroke(c, ln, rgba(darken(A, 0.35), 0.5), 2.2, 0.2); }
      penStroke(c, {{cx - 46, topY + 8}, {cx - 56, yb - s.crownH * 0.45}, {cx - 54, yb - 14}}, rgba(lighten(A, 0.5), 0.4), 3.4, 0.2);
      auto band = [&] { curve(c, {{cx - 67, yb - 18}, {cx, yb - 10}, {cx + 67, yb - 18}, {cx + 67, yb + 3}, {cx, yb + 12}, {cx - 67, yb + 3}}); };
      band(); paint(c, bothInk(bandC, ink, 2.8));
      penStroke(c, {{cx - 58, yb - 12}, {cx, yb - 5}, {cx + 58, yb - 12}}, rgba(lighten(bandC, 0.45), 0.5), 2.0, 0.2);
    } else if (s.kind == HK::Flat) {
      const double bx = yaw * 6.0;
      auto visor = [&] { curve(c, {{bx + yaw * 14 - 74, -46, 1}, {bx + yaw * 14 - 40, -32}, {bx + yaw * 20, -25}, {bx + yaw * 14 + 40, -32}, {bx + yaw * 14 + 74, -46, 1}, {bx, -40}}); };
      visor(); paint(c, bothInk(darken(A, 0.22), ink, 4.6));
      auto body = [&] { curve(c, {{bx - 104, -44}, {bx - 110, -76}, {bx - 90, -100}, {bx - 44, -108}, {bx, -106}, {bx + 44, -108}, {bx + 92, -98}, {bx + 110, -76}, {bx + 104, -44}, {bx + 60, -34}, {bx, -30}, {bx - 60, -34}}); };
      body(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, body, bx - 108, -110, bx + 108, -30);
      penStroke(c, {{bx - 66, -64}, {bx - 30, -92}, {bx + 14, -100}}, rgba(darken(A, 0.3), 0.6), 2.8, 0.25);
      penStroke(c, {{bx + 4, -100}, {bx + 44, -86}, {bx + 68, -60}}, rgba(darken(A, 0.3), 0.6), 2.8, 0.25);
      ell(c, bx, -107, 6, 5, 0, bothInk(lighten(A, 0.14), ink, 2.4));
    } else if (s.kind == HK::Beret) {
      const double bx = yaw * 6.0 + 6;
      auto body = [&] { curve(c, {{bx - 100, -48}, {bx - 116, -80}, {bx - 96, -112}, {bx - 52, -126}, {bx - 14, -140}, {bx + 34, -140}, {bx + 86, -120}, {bx + 116, -88}, {bx + 108, -56}, {bx + 62, -38}, {bx, -32}, {bx - 58, -38}}); };
      body(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, body, bx - 110, -142, bx + 110, -32);
      penStroke(c, {{bx - 70, -116}, {bx - 30, -130}, {bx + 20, -132}}, rgba(lighten(A, 0.5), 0.45), 4.0, 0.25);
      penStroke(c, {{bx - 92, -68}, {bx - 30, -54}, {bx + 40, -52}, {bx + 96, -66}}, rgba(darken(A, 0.4), 0.75), 3.0, 0.3);
      line(c, {{bx + 4, -140}, {bx + 12, -150}, {bx + 6, -155}}, ink, 5.5, true);
    } else if (s.kind == HK::Bandana) {
      const double bx = yaw * 5.0;
      // knot tails at the side
      Rgba tolc = darken(A, 0.08);
      for (int k = 0; k < 2; k++) {
        double sx = bx + 92, sy = -56 + k * 14;
        Pts t{{sx, sy, 1}, {sx + 34, sy + (k ? 16 : -6)}, {sx + 44, sy + (k ? 34 : 12)}, {sx + 26, sy + (k ? 36 : 18)}, {sx, sy + 14, 1}};
        piece(c, [&] { curve(c, t); }, k ? lighten(A, 0.08) : tolc, ink, 2.2, 2.8, {0.1, 0.95});
      }
      auto cloth = [&] { curve(c, {{bx - 104, -34}, {bx - 102, -82}, {bx - 78, -116}, {bx - 30, -134}, {bx, -136}, {bx + 34, -134}, {bx + 78, -116}, {bx + 102, -82}, {bx + 104, -34}, {bx + 70, -46}, {bx + 30, -54}, {bx, -56}, {bx - 30, -54}, {bx - 70, -46}}); };
      cloth(); paint(c, bothInk(A, ink, 5.2)); hatGrad(c, cloth, bx - 104, -136, bx + 104, -34, 0.22, 0.30);
      if (s.dots) { cloth(); clipped(c, [&] { for (int r = 0; r < 7; r++) for (int q = -5; q <= 5; q++) { double dx = bx + q * 24 + (r % 2 ? 12 : 0), dy = -128 + r * 17; ell(c, dx, dy, 4.2, 3.2, 0, fillInk(Rgba(s.b))); } }); }
      ell(c, bx + 92, -58, 10, 11, 0, bothInk(tolc, ink, 3.0));
      penStroke(c, {{bx - 70, -104}, {bx - 30, -124}, {bx + 12, -128}}, rgba(lighten(A, 0.5), 0.45), 3.6, 0.25);
    } else if (s.kind == HK::Toque) {
      const double bx = yaw * 6.0, bot = -48, top = -84;
      // pleated band
      auto band = [&] { curve(c, {{bx - 72, bot + 2, 1}, {bx - 76, top}, {bx - 40, top - 3}, {bx, top - 4}, {bx + 40, top - 3}, {bx + 76, top}, {bx + 72, bot + 2, 1}, {bx + 36, bot + 8}, {bx, bot + 10}, {bx - 36, bot + 8}}); };
      band(); paint(c, bothInk(A, ink, 5.0)); hatGrad(c, band, bx - 76, top, bx + 76, bot + 10, 0.2, 0.25);
      for (int i = -2; i <= 2; i++) line(c, {{bx + i * 25, top + 4}, {bx + i * 24, bot + 4}}, rgba(darken(A, 0.25), 0.55), 2.6, false);
      // puffy top
      const double ccx[] = {-56, -28, 0, 28, 56}, ccy[] = {-112, -128, -134, -128, -112}, cr[] = {30, 34, 36, 34, 30};
      for (int pass = 0; pass < 2; pass++) for (int i = 0; i < 5; i++) { ell(c, bx + ccx[i], ccy[i], cr[i], cr[i] * 0.92, 0, pass == 0 ? bothInk(A, ink, 4.0) : fillInk(A)); }
      auto puff = [&] { curve(c, {{bx - 86, -100}, {bx - 88, -118}, {bx - 64, -134}, {bx - 40, -146}, {bx - 14, -162}, {bx + 16, -162}, {bx + 44, -146}, {bx + 68, -132}, {bx + 90, -116}, {bx + 86, -100}, {bx + 60, -86}, {bx, -80}, {bx - 62, -88}}); };
      puff(); paint(c, fillInk(A)); puff(); clipped(c, [&] { Gradient g = c.createLinearGradient(bx - 88, -160, bx + 88, -84); g.addColorStop(0, "rgba(255,255,255,.35)").addColorStop(0.5, "rgba(255,255,255,0)"); g.addColorStop(1, "rgba(40,36,46,.26)"); c.fillStyle(Paint(g)); c.fillRect(bx - 100, -170, 200, 100); });
      penStroke(c, {{bx - 54, -132}, {bx - 36, -118}, {bx - 34, -94}}, rgba(darken(A, 0.4), 0.55), 2.8, 0.25);
      penStroke(c, {{bx + 8, -148}, {bx + 6, -124}, {bx + 10, -94}}, rgba(darken(A, 0.4), 0.55), 2.8, 0.25);
      penStroke(c, {{bx + 54, -132}, {bx + 40, -116}, {bx + 42, -94}}, rgba(darken(A, 0.4), 0.55), 2.8, 0.25);
      // band back on top of the puff bottom
      band(); paint(c, fillInk(A)); band(); paint(c, strokeInk(ink, 5.0));
      for (int i = -2; i <= 2; i++) line(c, {{bx + i * 25, top + 3}, {bx + i * 24, bot + 4}}, rgba(darken(A, 0.28), 0.6), 2.6, false);
      penStroke(c, {{bx - 68, bot - 2}, {bx, bot + 6}, {bx + 68, bot - 2}}, rgba(darken(A, 0.3), 0.6), 2.8, 0.5);
    } else if (s.kind == HK::Scarf) {
      const double bx = yaw * 4.0;
      auto strip = [&](const Pts& p, const Rgba& col) {
        auto shape = [&] { curve(c, p); };
        piece(c, shape, col, ink, 2.6, 4.0, {0.05, 0.97});
        if (s.dots) { shape(); clipped(c, [&] { for (int r = 0; r < 10; r++) for (int q = -7; q <= 7; q++) { double dx = q * 22 + (r % 2 ? 11 : 0), dy = -130 + r * 22; ell(c, dx, dy, 3.8, 3.0, 0, fillInk(rgba(Rgba(s.b), 0.85))); } }); }
        shape(); { Gradient g = c.createLinearGradient(bx - 110, -100, bx + 110, 80); g.addColorStop(0, "rgba(255,250,240,.20)").addColorStop(0.5, "rgba(255,255,255,0)"); g.addColorStop(1, "rgba(18,18,40,.22)"); c.fillStyle(Paint(g)); c.fill(); }
      };
      // top wrap
      strip({{bx - 108, -34}, {bx - 106, -82}, {bx - 82, -114}, {bx - 32, -132}, {bx, -134}, {bx + 32, -132}, {bx + 82, -114}, {bx + 106, -82}, {bx + 108, -34}, {bx + 84, -40}, {bx + 64, -86}, {bx + 30, -104}, {bx, -107}, {bx - 30, -104}, {bx - 64, -86}, {bx - 84, -40}}, A);
      for (int sgn : {-1, 1}) {
        std::vector<P3> side = {{sgn * 82.0, -44, 60}, {sgn * 106.0, -30, 26}, {sgn * 110.0, 14, 18}, {sgn * 96.0, 52, 28}, {sgn * 70.0, 82, 40}, {sgn * 40.0, 92, 52}, {sgn * 48.0, 66, 68}, {sgn * 74.0, 44, 76}, {sgn * 88.0, 14, 74}, {sgn * 86.0, -24, 78}};
        Pts q = proj(side, 0, 0); for (auto& pt : q) pt.x += bx;
        strip(q, A);
      }
      Pts chin = proj({{-62, 74, 46}, {-32, 92, 56}, {0, 100, 60}, {32, 92, 56}, {62, 74, 46}, {46, 72, 62}, {22, 86, 74}, {0, 90, 80}, {-22, 86, 74}, {-46, 72, 62}}, 0, 0); for (auto& pt : chin) pt.x += bx;
      strip(chin, A);
    } else if (s.kind == HK::Headband) {
      const double bx = yaw * 6.0;
      auto band = [&] { curve(c, {{bx - 104, -56}, {bx - 60, -66}, {bx, -70}, {bx + 60, -66}, {bx + 104, -56}, {bx + 104, -38}, {bx + 60, -44}, {bx, -48}, {bx - 60, -44}, {bx - 104, -38}}); };
      band(); paint(c, bothInk(A, ink, 4.6)); band(); { Gradient g = c.createLinearGradient(bx - 104, -70, bx + 104, -38); g.addColorStop(0, "rgba(255,250,235,.3)").addColorStop(0.5, "rgba(255,255,255,0)"); g.addColorStop(1, "rgba(18,18,40,.28)"); c.fillStyle(Paint(g)); c.fill(); }
      penStroke(c, {{bx - 88, -52}, {bx, -62}, {bx + 88, -52}}, rgba(lighten(A, 0.55), 0.55), 2.4, 0.25);
      if (s.badge) { ell(c, bx, -60, 9, 8, 0, bothInk(lighten(A, 0.3), ink, 2.2)); }
    }
  };
}

// ------------------------------------------------------------------ outfits
struct Outfit {
  const char* main = "#33405e";
  const char* shirt = ""; const char* tie = ""; const char* tie2 = "";
  int tieStyle = 0; double tieLen = 0;            // 0 none, 1 long, 2 bow, 3 ascot, 4 hanging scarf/neckerchief
  int collar = 0; const char* lapel = ""; double vEnd = 46;   // 0 lapels + shirt V, 1 V-neck inner, 2 crew, 3 shirt collar + tie, 4 high collar, 5 scoop
  const char* buttons = ""; int nButtons = 0; bool doubleRow = false;
  double btnY = 74, btnDY = 24, btnX = 6, btnR = 4.4;
  const char* belt = ""; const char* buckle = "#e6bf55"; double beltY = 146, beltH = 13;
  const char* patch = ""; double patchX = 28, patchY = 46, patchW = 15, patchH = 22; int patchKind = 0;   // 0 rect, 1 shield badge
  int pattern = 0; const char* pcol = ""; const char* pcol2 = ""; double pstep = 0;   // 1 stripesH, 2 stripesV, 3 plaid, 4 pinstripe, 5 dots, 6 placket
  const char* susp = ""; const char* susp2 = "";
  const char* bib = ""; double bibTop = 52;
  const char* apron = ""; double apronTop = 20; double apronW = 34;
  const char* harness = "";
  bool reflect = false; const char* reflectCol = ""; double reflectY = 140;
  bool kangaroo = false; bool robe = false; bool towel = false;
  const char* hem = ""; double hemY = 0.87;
  bool pocket = false; bool chestPocket = false; bool epaulettes = false; bool placket = false;
  bool quilt = false; double quiltStep = 30;
};

static Outfit suit(const char* main, const char* shirt, const char* tie, const char* btn = "#e2b957", int n = 3, const char* hem = "#262b3d", const char* lapel = "") {
  Outfit o; o.main = main; o.shirt = shirt; o.tie = tie; o.collar = 0; o.tieStyle = (tie && tie[0]) ? 1 : 0; o.vEnd = 48; o.tieLen = 56;
  o.buttons = btn; o.nButtons = n; o.btnY = 76; o.btnDY = 23; o.hem = hem; o.hemY = 0.87; o.lapel = lapel; o.placket = true;
  return o;
}
static Outfit uni(const char* main, const char* shirt, const char* tie, const char* btn = "", int n = 0) {
  Outfit o; o.main = main; o.shirt = shirt; o.tie = tie; o.collar = 3; o.tieStyle = (tie && tie[0]) ? 1 : 0; o.vEnd = 20; o.tieLen = 54;
  o.buttons = btn; o.nButtons = n; o.btnY = 76; o.btnDY = 23; o.placket = n > 0;
  return o;
}
static Outfit tee(const char* main, const char* neck = "", const char* hem = "") { Outfit o; o.main = main; o.collar = 2; o.shirt = neck; o.hem = hem; return o; }
static Outfit knit(const char* main, const char* inner, const char* btn, int n = 3, const char* hem = "", double vEnd = 28) {
  Outfit o; o.main = main; o.collar = 1; o.shirt = inner; o.vEnd = vEnd; o.buttons = btn; o.nButtons = n; o.btnY = 78; o.btnDY = 22; o.hem = hem; o.placket = n > 0; return o;
}
static Outfit labcoat(const char* inner, const char* btn = "#a3a097") {
  Outfit o; o.main = "#f1efe9"; o.collar = 1; o.shirt = inner; o.vEnd = 44; o.buttons = btn; o.nButtons = 4;
  o.btnY = 64; o.btnDY = 22; o.btnX = 0; o.btnR = 3.7; o.pocket = true; o.chestPocket = true; o.hem = inner; o.hemY = 0.94;
  return o;
}

static void drawTie(Canvas& c, double x, const Outfit& o, double vEnd) {
  if (!o.tie[0] || !o.tieStyle) return;
  const Rgba ink(INK), tc(o.tie), dk = darken(tc, 0.32);
  if (o.tieStyle == 2) {
    for (int s : {-1, 1}) {
      Pts q{{x, 8, 1}, {x + s * 23.0, 0, 1}, {x + s * 26.0, 20, 1}, {x, 11, 1}};
      piece(c, [&] { poly(c, q); }, tc, dk, 1.2, 2.0);
      if (o.tie2[0]) { line(c, {{x + s * 8.0, 8}, {x + s * 20.0, 5}}, Rgba(o.tie2), 3.0, false); line(c, {{x + s * 8.0, 11}, {x + s * 21.0, 15}}, Rgba(o.tie2), 3.0, false); }
    }
    ell(c, x, 9, 6.5, 8, 0, bothInk(tc, ink, 2.6));
  } else if (o.tieStyle == 3) {
    for (int s : {-1, 1}) {
      Pts q{{x, 2, 1}, {x + s * 18.0, -6, 1}, {x + s * 24.0, 10, 1}, {x + s * 8.0, 28}, {x, 14, 1}};
      piece(c, [&] { curve(c, q); }, s > 0 ? tc : lighten(tc, 0.1), dk, 1.2, 2.2);
    }
    ell(c, x, 14, 7.5, 9, 0, bothInk(tc, ink, 2.6));
    line(c, {{x - 6, 20}, {x - 8, 36}}, dk, 5.0, false); line(c, {{x + 4, 21}, {x + 6, 37}}, dk, 5.0, false);
  } else if (o.tieStyle == 4) {
    Pts band{{x - 42, -12}, {x + 42, -12}, {x + 36, 10}, {x, 17}, {x - 36, 10}};
    piece(c, [&] { curve(c, band); }, tc, dk, 1.3, 2.4);
    double sx = x - 4;
    Pts t{{sx - 8, 10, 1}, {sx + 8, 10, 1}, {sx + 11, 86}, {sx + 1, 95, 1}, {sx - 9, 86}};
    piece(c, [&] { poly(c, t); }, tc, dk, 1.3, 2.4);
    for (int i = 0; i < 4; i++) line(c, {{sx - 6.0 + i * 4, 86}, {sx - 6.0 + i * 4, 96}}, dk, 2.2, false);
    if (o.tie2[0]) { line(c, {{sx - 6, 20}, {sx - 6, 80}}, Rgba(o.tie2), 2.4, false); line(c, {{sx + 5, 20}, {sx + 5, 80}}, Rgba(o.tie2), 2.4, false); }
  } else {
    const double tl = o.tieLen > 0 ? o.tieLen : vEnd + 18;
    Pts blade{{x - 5.5, 8, 1}, {x + 5.5, 8, 1}, {x + 8.5, tl - 8}, {x + 0.5, tl, 1}, {x - 7.5, tl - 8}};
    Pts knot{{x - 8, -6, 1}, {x + 8, -6, 1}, {x + 6, 10, 1}, {x - 6, 10, 1}};
    piece(c, [&] { poly(c, blade); }, tc, dk, 1.2, 2.0);
    if (o.tie2[0]) { poly(c, blade); clipped(c, [&] { for (double yy = 14; yy < tl + 8; yy += 12) line(c, {{x - 22, yy + 9}, {x + 22, yy}}, Rgba(o.tie2), 4.2, false); }); }
    piece(c, [&] { poly(c, knot); }, tc, dk, 1.2, 2.2);
  }
}

static void paintOutfit(Canvas& c, const Body& b, double yaw, const Outfit& o) {
  const Rgba ink(INK); const double h = b.h, x = front(yaw), hem = o.hemY * h;
  const Rgba main(o.main);
  // 1. cloth, flecks and woven patterns
  c.fillStyle(main); c.fillRect(-150, -30, 300, h + 40);
  weave(c, b, darken(main, 0.3), lighten(main, 0.3), 11, 0.85);
  if (o.pattern == 1) { // horizontal stripes
    double per = o.pstep > 0 ? o.pstep : 30, w = per * 0.5; Rgba pc(o.pcol);
    for (double yy = -14; yy < h + 24; yy += per) line(c, {{-140, yy + 2}, {x * 0.4, yy}, {140, yy - 2}}, pc, w, true);
  } else if (o.pattern == 2) { // vertical stripes
    double per = o.pstep > 0 ? o.pstep : 26, w = per * 0.5; Rgba pc(o.pcol);
    for (double u = -156; u <= 156; u += per) line(c, {{u, -20}, {u * 0.94 + x * 0.5, -10}, {u * 0.94, h + 12}}, pc, w, false);
  } else if (o.pattern == 3) { // plaid
    double per = o.pstep > 0 ? o.pstep : 28; Rgba pc(o.pcol), pc2(o.pcol2);
    for (double u = -160; u <= 160; u += per) { line(c, {{u, -20}, {u * 0.94, h + 12}}, pc, 6.5, false); line(c, {{u + 10, -20}, {u * 0.94 + 10, h + 12}}, rgba(lighten(Rgba(o.pcol), 0.35), 0.75), 2.2, false); }
    for (double yy = -12; yy < h + 24; yy += per) { line(c, {{-140, yy + 2}, {x * 0.4, yy}, {140, yy - 2}}, pc2, 5.5, true); line(c, {{-140, yy + 11}, {x * 0.4, yy + 9}, {140, yy + 7}}, rgba(Rgba(o.pcol2), 0.75), 2.2, true); }
  } else if (o.pattern == 4) { // pinstripe
    double per = o.pstep > 0 ? o.pstep : 14; Rgba pc(o.pcol);
    for (double u = -154; u <= 154; u += per) line(c, {{u, -20}, {u * 0.94, h + 12}}, rgba(pc, 0.85), 2.6, false);
  } else if (o.pattern == 5) { // polka dots
    double per = o.pstep > 0 ? o.pstep : 18; Rgba pc(o.pcol);
    for (int r = 0, yy = -12; yy < h + 20; r++, yy += per) for (double u = -160 + (r % 2 ? per * 0.5 : 0); u <= 160; u += per) ell(c, u, yy, per * 0.17, per * 0.17, 0, fillInk(pc));
  }
  if (o.quilt) {
    for (double yy = 22; yy < hem - 8; yy += o.quiltStep) {
      penStroke(c, {{-140, yy - 6}, {x * 0.5, yy + 5}, {140, yy - 6}}, rgba(darken(main, 0.42), 0.8), 3.2, 0.4);
      penStroke(c, {{-130, yy + 3}, {x * 0.5, yy + 13}, {130, yy + 3}}, rgba(lighten(main, 0.45), 0.3), 2.2, 0.25);
    }
  }
  // 2. hem (trousers and so on)
  if (o.hem[0]) { c.fillStyle(Rgba(o.hem)); c.fillRect(-150, hem, 300, h - hem + 24); penStroke(c, {{-100, hem}, {x * 0.6, hem + 2}, {100, hem}}, ink, 3.0, 0.8); }
  // 3. collar, shirt and tie
  const Rgba lap = o.lapel[0] ? Rgba(o.lapel) : darken(main, 0.26);
  if (o.collar == 0) {
    double ve = o.vEnd;
    if (o.shirt[0]) { poly(c, {{x - 30, -22}, {x + 30, -22}, {x + 3, ve}, {x - 3, ve}}); paint(c, fillInk(Rgba(o.shirt))); }
    if (o.tieStyle != 4) drawTie(c, x, o, ve);
    for (int s : {-1, 1}) {
      Pts f{{x + s * 26.0, -20, 1}, {x + s * 44.0, -16, 1}, {x + s * 41.0, 12}, {x + s * 27.0, ve * 0.55 + 8, 1}, {x + s * 3.0, ve, 1}, {x + s * 13.0, 22}};
      piece(c, [&] { curve(c, f); }, lap, ink, 1.2, 2.6);
      penStroke(c, {{x + s * 38.0, -8}, {x + s * 35.0, 12}, {x + s * 25.0, ve * 0.55 + 2}}, rgba(lighten(lap, 0.42), 0.55), 1.8, 0.15);
    }
    if (o.tieStyle == 4) drawTie(c, x, o, ve);
  } else if (o.collar == 1) {
    double ve = o.vEnd;
    poly(c, {{x - 28, -22}, {x + 28, -22}, {x + 1.5, ve}, {x - 1.5, ve}}); paint(c, bothInk(Rgba(o.shirt), darken(main, 0.34), 2.2));
    penStroke(c, {{x - 22, -12}, {x - 1, ve - 5}, {x + 22, -12}}, rgba(lighten(Rgba(o.shirt), 0.3), 0.8), 2.0, 0.3);
    if (o.tie[0]) drawTie(c, x, o, ve);
  } else if (o.collar == 2) {
    if (o.shirt[0]) {
      curve(c, {{x - 28, -24}, {x - 20, -2}, {x, 10}, {x + 20, -2}, {x + 28, -24}}); paint(c, fillInk(Rgba(o.shirt)));
      penStroke(c, {{x - 24, -12}, {x - 12, 4}, {x, 9}, {x + 12, 4}, {x + 24, -12}}, darken(Rgba(o.shirt), 0.32), 2.6, 0.4);
    } else penStroke(c, {{x - 23, -10}, {x - 11, 6}, {x, 11}, {x + 11, 6}, {x + 23, -10}}, darken(main, 0.32), 3.0, 0.4);
    if (o.tie[0]) drawTie(c, x, o, 20);
  } else if (o.collar == 3) {
    double ve = o.vEnd > 8 ? o.vEnd : 20;
    if (o.shirt[0]) {
      poly(c, {{x - 25, -22}, {x + 25, -22}, {x + 3, ve}, {x - 3, ve}}); paint(c, fillInk(Rgba(o.shirt)));
      for (int s : {-1, 1}) { Pts f{{x, ve - 8, 1}, {x + s * 30.0, -20, 1}, {x + s * 38.0, -4}, {x + s * 16.0, 16}}; piece(c, [&] { curve(c, f); }, Rgba(o.shirt), darken(Rgba(o.shirt), 0.4), 1.0, 1.8); }
    }
    if (o.tie[0]) drawTie(c, x, o, ve);
  } else if (o.collar == 4) {
    auto band = [&] { curve(c, {{x - 30, -24}, {x + 30, -24}, {x + 28, 4}, {x + 12, 13}, {x, 15}, {x - 12, 13}, {x - 28, 4}}); };
    band(); paint(c, bothInk(o.lapel[0] ? lap : lighten(main, 0.06), darken(main, 0.35), 2.6));
    for (int i = -2; i <= 2; i++) line(c, {{x + i * 9.0, -20}, {x + i * 8.0, 10}}, rgba(darken(o.lapel[0] ? lap : main, 0.3), 0.55), 2.0, false);
  } else if (o.collar == 5) {
    if (o.shirt[0]) { curve(c, {{x - 30, -24}, {x - 26, 4}, {x - 12, 20}, {x, 24}, {x + 12, 20}, {x + 26, 4}, {x + 30, -24}}); paint(c, fillInk(Rgba(o.shirt))); }
    penStroke(c, {{x - 27, -8}, {x - 22, 8}, {x - 10, 20}, {x, 23}, {x + 10, 20}, {x + 22, 8}, {x + 27, -8}}, darken(main, 0.34), 3.4, 0.4);
  }
  // 4. suspenders
  if (o.susp[0]) {
    Rgba sc(o.susp), s2(o.susp2[0] ? Rgba(o.susp2) : lighten(Rgba(o.susp), 0.4));
    for (int s : {-1, 1}) {
      double sx = x * 0.75 + s * 27.0;
      auto strap = [&] { curve(c, {{sx - 7, -22, 1}, {sx + 7, -22, 1}, {sx + 8, h * 0.45}, {sx + 8, hem + 8, 1}, {sx - 8, hem + 8, 1}, {sx - 8, h * 0.45}}); };
      piece(c, strap, sc, darken(sc, 0.4), 1.4, 2.2, {0.05, 0.97});
      c.setLineDash({4.0, 5.0}); line(c, {{sx - 3.5, -16}, {sx - 3.5, hem + 2}}, s2, 2.0, false); line(c, {{sx + 4.5, -16}, {sx + 4.5, hem + 2}}, s2, 2.0, false); c.setLineDash({});
      c.beginPath(); c.roundRect(sx - 9, h * 0.50, 18, 13, 3); paint(c, bothInk(Rgba("#e2b957"), Rgba("#7a5a1c"), 2.0));
    }
  }
  // 5. reflective stripes, harness
  if (o.reflect) {
    Rgba rc(o.reflectCol[0] ? Rgba(o.reflectCol) : Rgba("#a5322c"));
    for (int s : {-1, 1}) { double sx = x * 0.7 + s * 34.0; auto st = [&] { poly(c, {{sx - 6, -20}, {sx + 6, -20}, {sx + 7, hem + 8}, {sx - 7, hem + 8}}); }; piece(c, st, rc, darken(rc, 0.4), 1.2, 2.2); c.setLineDash({5.0, 5.0}); line(c, {{sx, -16}, {sx, hem + 4}}, Rgba("#f1d9a0"), 2.2, false); c.setLineDash({}); }
    double ry = o.reflectY; auto band = [&] { curve(c, {{-130, ry - 7}, {x * 0.6, ry - 5}, {130, ry - 7}, {130, ry + 8}, {x * 0.6, ry + 10}, {-130, ry + 8}}); };
    band(); paint(c, bothInk(Rgba("#e5b43a"), Rgba("#6b4a12"), 2.8)); line(c, {{-120, ry + 1}, {x * 0.6, ry + 3}, {120, ry + 1}}, Rgba("#d7dde4"), 3.4, true);
  }
  if (o.harness[0]) {
    Rgba hc(o.harness);
    for (int s : {-1, 1}) {
      double sx = x * 0.7 + s * 25.0;
      auto st = [&] { curve(c, {{sx - 7, -22, 1}, {sx + 7, -22, 1}, {sx + 8.5, o.beltY - 4, 1}, {sx - 8.5, o.beltY - 4, 1}}); };
      piece(c, st, hc, darken(hc, 0.5), 1.4, 2.2, {0.05, 0.97});
      line(c, {{sx, -16}, {sx + 0.8, o.beltY - 8}}, darken(hc, 0.55), 2.6, false);
      line(c, {{sx - 4, -14}, {sx - 3.6, o.beltY - 8}}, rgba(lighten(hc, 0.5), 0.6), 1.8, false);
    }
  }
  // 6. hoodie pocket and strings
  if (o.kangaroo) {
    Rgba hood = darken(main, 0.14); curve(c, {{x - 40, -18}, {x - 54, 4}, {x - 36, 22}, {x, 26}, {x + 36, 22}, {x + 54, 4}, {x + 40, -18}}); paint(c, bothInk(hood, ink, 2.8));
    Pts pocket{{x - 40, hem - 64}, {x + 40, hem - 64}, {x + 50, hem - 26}, {x + 44, hem - 14}, {x, hem - 10}, {x - 44, hem - 14}, {x - 50, hem - 26}};
    piece(c, [&] { curve(c, pocket); }, lighten(main, 0.07), darken(main, 0.4), 1.4, 2.6, {0.05, 0.97});
    for (int s : {-1, 1}) { double sx = x + s * 11.0; line(c, {{sx, 20}, {sx + s * 2, 46}}, Rgba("#efece2"), 3.4, true); ell(c, sx + s * 2, 48, 3.6, 4.4, 0, bothInk(Rgba("#d9d4c6"), ink, 1.8)); }
  }
  if (o.robe) {
    Rgba wc = o.shirt[0] ? Rgba(o.shirt) : Rgba("#f1eee6");
    for (int s : {-1, 1}) { Pts bnd{{x + s * 3.0, 18, 1}, {x + s * 18.0, 12, 1}, {x + s * 19.0, 86, 1}, {x + s * 5.0, 88, 1}}; piece(c, [&] { poly(c, bnd); }, wc, darken(wc, 0.35), 1.0, 2.0); }
  }
  if (o.towel) {
    Rgba tc("#eeeae0"), tdk("#8c8578");
    // the tail hangs over the chest on the picture's right
    double tx = x + 20.0, ty0 = 4, ty1 = 118;
    auto tail = [&] { curve(c, {{tx - 15, ty0, 1}, {tx + 15, ty0, 1}, {tx + 17, ty1 - 14}, {tx + 10, ty1}, {tx, ty1 + 4}, {tx - 11, ty1}, {tx - 17, ty1 - 14}}); };
    piece(c, tail, tc, tdk, 1.4, 2.6, {0.2, 0.97});
    for (int i = 0; i < 4; i++) line(c, {{tx - 12.0 + i * 8.0, ty1 - 2}, {tx - 12.0 + i * 8.0, ty1 + 9}}, tdk, 2.2, false);
    penStroke(c, {{tx - 9, ty0 + 12}, {tx - 7, ty0 + 44}, {tx - 8, ty1 - 18}}, rgba(lighten(tc, 0.5), 0.85), 2.8, 0.2);
    penStroke(c, {{tx + 8, ty0 + 18}, {tx + 9, ty0 + 52}, {tx + 8, ty1 - 26}}, rgba(tdk, 0.45), 2.2, 0.2);
    // the roll round the neck
    auto band = [&] { curve(c, {{x - 46, -20}, {x - 42, 2}, {x - 18, 16}, {x + 10, 20}, {x + 34, 10}, {x + 46, -12}, {x + 26, -2}, {x, 4}, {x - 26, -2}}); };
    piece(c, band, tc, tdk, 1.4, 2.6);
    penStroke(c, {{x - 38, -8}, {x - 14, 7}, {x + 10, 11}}, rgba(lighten(tc, 0.5), 0.85), 2.6, 0.2);
  }
  // 7. pockets
  if (o.pocket) {
    for (int s : {-1, 1}) { double px = x * 0.86 + s * 31.0, py = h * 0.62; c.beginPath(); c.roundRect(px - 19, py, 38, 6, 2); paint(c, bothInk(darken(main, 0.06), darken(main, 0.4), 1.8)); }
  }
  if (o.chestPocket) {
    double px = x + 30.0, py = 55;
    c.beginPath(); c.roundRect(px - 11, py - 12, 23, 25, 3); paint(c, bothInk(lighten(main, 0.04), darken(main, 0.38), 2.2));
    line(c, {{px - 11, py - 3}, {px + 12, py - 3}}, darken(main, 0.38), 2.0, false);
  }
  // 8. apron
  if (o.apron[0]) {
    Rgba ac(o.apron), adk = darken(ac, 0.38);
    if (o.apronTop < 40) for (int s : {-1, 1}) { double sx = x * 0.8 + s * 26.0; auto st = [&] { curve(c, {{sx - 6, -22, 1}, {sx + 6, -22, 1}, {sx + 7, o.apronTop + 8, 1}, {sx - 7, o.apronTop + 8, 1}}); }; piece(c, st, ac, adk, 1.4, 2.2); }
    double aw = o.apronW, at = o.apronTop > 8 ? o.apronTop : 20;
    Pts ap{{x - aw, at, 1}, {x + aw, at, 1}, {x + aw + 6, h * 0.72}, {x + aw + 7, hem + 6, 1}, {x, hem + 9}, {x - aw - 7, hem + 6, 1}, {x - aw - 6, h * 0.72}};
    piece(c, [&] { curve(c, ap); }, ac, adk, 1.5, 2.8, {0.05, 0.97});
    penStroke(c, {{x - aw + 2, at + 6}, {x - aw - 2, h * 0.70}, {x - aw - 3, hem}}, rgba(lighten(ac, 0.5), 0.5), 2.4, 0.2);
    // waist tie
    penStroke(c, {{-110, h * 0.63}, {x * 0.6, h * 0.645}, {110, h * 0.63}}, adk, 5.0, 0.7);
  }
  // 9. bib overalls
  if (o.bib[0]) {
    Rgba bc(o.bib), bdk = darken(bc, 0.42);
    for (int s : {-1, 1}) { double sx = x * 0.75 + s * 27.0; auto st = [&] { curve(c, {{sx - 7.5, -22, 1}, {sx + 7.5, -22, 1}, {sx + 8.5, o.bibTop + 4, 1}, {sx - 8.5, o.bibTop + 4, 1}}); }; piece(c, st, bc, bdk, 1.4, 2.2); }
    Pts bp{{x - o.apronW - 6, o.bibTop, 1}, {x + o.apronW + 6, o.bibTop, 1}, {x + o.apronW + 12, h * 0.76}, {x + o.apronW + 11, hem + 8, 1}, {x, hem + 11}, {x - o.apronW - 11, hem + 8, 1}, {x - o.apronW - 12, h * 0.76}};
    piece(c, [&] { curve(c, bp); }, bc, bdk, 1.5, 2.8, {0.05, 0.97});
    for (int s : {-1, 1}) button(c, x + s * (o.apronW + 2), o.bibTop + 9, 5.0, Rgba("#e2b957"));
    c.setLineDash({4.0, 4.0}); line(c, {{x - o.apronW - 6, o.bibTop + 8}, {x - o.apronW - 10, hem + 2}}, rgba(lighten(bc, 0.5), 0.55), 1.8, false); line(c, {{x + o.apronW + 6, o.bibTop + 8}, {x + o.apronW + 10, hem + 2}}, rgba(lighten(bc, 0.5), 0.55), 1.8, false); c.setLineDash({});
  }
  // 10. placket and buttons
  if (o.pattern == 6 && o.pcol[0]) {
    double pw = o.pstep > 0 ? o.pstep : 14; Rgba pc(o.pcol);
    auto st = [&] { curve(c, {{x - pw * 0.5, -22, 1}, {x + pw * 0.5, -22, 1}, {x + pw * 0.5 + 1, hem + 8, 1}, {x - pw * 0.5 + 1, hem + 8, 1}}); };
    piece(c, st, pc, darken(pc, 0.42), 1.2, 2.2);
  }
  if (o.placket) penStroke(c, {{x, o.vEnd + 6}, {x + 1, (o.vEnd + hem) * 0.55}, {x, hem - 4}}, darken(main, 0.34), 3.2, 0.7);
  if (o.buttons[0] && o.nButtons > 0) {
    for (int i = 0; i < o.nButtons; i++) {
      double yy = o.btnY + i * o.btnDY; if (yy > hem - 4) break;
      if (o.doubleRow) { button(c, x - 14, yy, o.btnR, Rgba(o.buttons)); button(c, x + 14, yy, o.btnR, Rgba(o.buttons)); }
      else button(c, x + o.btnX, yy, o.btnR, Rgba(o.buttons));
    }
  }
  // 11. chest patch or shield
  if (o.patch[0]) {
    double px = x + o.patchX, py = o.patchY; Rgba pc(o.patch);
    if (o.patchKind == 1) {
      poly(c, {{px - 9, py - 11}, {px + 9, py - 11}, {px + 10, py + 2}, {px, py + 13}, {px - 10, py + 2}}); paint(c, bothInk(pc, Rgba("#6b4a12"), 2.4));
      ell(c, px, py - 1, 3.2, 3.2, 0, fillInk(Rgba("#fff3c4")));
    } else {
      c.beginPath(); c.roundRect(px - o.patchW * 0.5, py - o.patchH * 0.5, o.patchW, o.patchH, 3); paint(c, bothInk(pc, darken(pc, 0.4), 2.4));
      line(c, {{px - o.patchW * 0.28, py - o.patchH * 0.20}, {px + o.patchW * 0.28, py - o.patchH * 0.20}}, rgba(darken(pc, 0.42), 0.7), 2.0, false);
    }
  }
  // 12. belt
  if (o.belt[0]) {
    double by = o.beltY, hh = o.beltH * 0.5; Rgba bc(o.belt);
    auto bb = [&] { curve(c, {{-132, by - hh}, {x * 0.6, by - hh + 2.5}, {132, by - hh}, {132, by + hh}, {x * 0.6, by + hh + 2.5}, {-132, by + hh}}); };
    bb(); paint(c, bothInk(bc, darken(bc, 0.55), 3.0));
    penStroke(c, {{-118, by - hh + 3}, {x * 0.6, by - hh + 5}, {118, by - hh + 3}}, rgba(lighten(bc, 0.45), 0.55), 2.2, 0.25);
    if (o.buckle[0]) {
      double kx = x * 0.9;
      c.beginPath(); c.roundRect(kx - 10, by - hh - 2, 20, hh * 2 + 4, 3.4); paint(c, bothInk(Rgba(o.buckle), darken(Rgba(o.buckle), 0.5), 2.6));
      c.beginPath(); c.roundRect(kx - 4.6, by - hh * 0.5, 9.2, hh, 1.8); paint(c, fillInk(darken(bc, 0.4))); line(c, {{kx - 4, by}, {kx + 4, by}}, Rgba(o.buckle), 2.0, false);
    }
  }
  // 13. epaulettes
  if (o.epaulettes) {
    for (int s : {-1, 1}) {
      double ex = x * 0.4 + s * 42.0;
      c.beginPath(); c.roundRect(ex - 16, 0, 32, 9, 4.5); paint(c, bothInk(lap, ink, 2.2));
      ell(c, x * 0.4 + s * 52.0, 4.5, 3.0, 3.0, 0, fillInk(Rgba("#e2b957")));
    }
  }
}

// ------------------------------------------------------------------ builder
struct Lib {
  Cast c;
  Lib(const char* code, const char* bodyCol = "#888888", double wt = 56, double wm = 62, double wb = 65, double bh = 184, double legs = 230, double hs = 1) {
    c.name = code; c.body = {.wt = wt, .wm = wm, .wb = wb, .h = bh, .col = bodyCol}; c.legs = legs; c.h = hs;
    c.eyeX = 29; c.eyeS = 1.06; c.browY = -6; c.cut = {{{1.7, 14}, {1.8, -12}, {1.4, 32}, {1.6, 8}, {0.9, -6}}};
  }
  Lib& hair(HS st, const HairCol& col, double v = 1) { c.hair = makeHair(st, col, v); return *this; }
  Lib& face(double ex = 29, double ey = 0, double es = 1.06, double by = -6, double my = 0, double btop = -1e9) { c.eyeX = ex; c.eyeY = ey; c.eyeS = es; c.browY = by; c.mouthY = my; c.browTop = btop; return *this; }
  Lib& glasses(const char* col, double r = 27.0, double w = 5.0, bool dark = false, const char* tint = "#dfe9ee") { c.glasses.on = true; c.glasses.col = col; c.glasses.r = r; c.glasses.w = w; c.glasses.dark = dark; c.glasses.tint = tint; return *this; }
  Lib& facial(Beard b, Mo m, const HairCol& col, const HairCol* mcol = nullptr) {
    auto f = facialFn(b, m, col, mcol ? *mcol : col);
    if (c.extra) { auto prev = c.extra; c.extra = [prev, f](Canvas& k, double y, double p) { prev(k, y, p); f(k, y, p); }; } else c.extra = f;
    return *this;
  }
  Lib& tufts(const HairCol& col, double size = 1) {
    auto f = [col, size](Canvas& k, double y, double p) { sideTufts(k, y, p, col, size); };
    if (c.extra) { auto prev = c.extra; c.extra = [prev, f](Canvas& k, double y, double p) { prev(k, y, p); f(k, y, p); }; } else c.extra = f;
    return *this;
  }
  Lib& outfit(const Outfit& o) { c.outfit = [o](Canvas& k, const Body& b, double yaw) { paintOutfit(k, b, yaw, o); }; return *this; }
  Lib& skirt(const char* col, double len, const char* apron = "", double flare = 1.0) { c.skirt = makeSkirt(col, len, apron, flare); return *this; }
  Lib& hat(const HatSpec& s) { c.hat = makeHat(s); return *this; }
};

}  // namespace

std::map<std::string, Cast> libraryCasts() {
  std::map<std::string, Cast> m;
  auto add = [&](Lib& l, std::initializer_list<const char*> aliases) {
    Cast c = l.c;
    for (auto* a : aliases) m[a] = c;
    m[c.name] = c;
  };

  // ---------------------------------------------------------------- 01-10: sky, sea and weather
  { Lib l("c01_pilot_captain", "#1c2b4e"); l.hair(HS::Short, HAIR_DARK).glasses("#1a1a20", 24, 5.6, true).facial(Beard::None, Mo::Handlebar, HAIR_BLACK, &HAIR_BLACK);
    l.hat(peaked("#1f2e54", "#d9ae4a", "#e2b957", "#0f1730"));
    l.outfit(suit("#1c2b4e", "#eef0f2", "#16213c", "#e2b957", 3, "")); add(l, {"pilot_captain"}); }
  { Lib l("c02_copilot_young", "#e9ecf0"); l.hair(HS::Short, HAIR_BROWN);
    auto o = tee("#e9ecf0", "#e9ecf0"); o.tie = "#6a7f9e"; o.tieStyle = 1; o.tieLen = 50; o.chestPocket = true; o.hem = "#232833"; l.outfit(o); add(l, {"copilot_young"}); }
  { Lib l("c03_flight_attendant", "#22325a"); l.hair(HS::Bun, HAIR_BROWN);
    auto o = tee("#22325a"); o.collar = 1; o.shirt = "#f2f1ec"; o.vEnd = 38; o.tie = "#b8323a"; o.tieStyle = 3; o.buttons = "#e2b957"; o.nButtons = 3; o.btnY = 64; o.btnDY = 26; o.btnX = 0; o.placket = true; l.outfit(o);
    l.skirt("#22325a", 162); add(l, {"flight_attendant"}); }
  { Lib l("c04_air_controller", "#9fbcd8"); l.hair(HS::Short, HAIR_BLACK).glasses("#1a1a20", 26, 6.0);
    auto o = tee("#9fbcd8", "#9fbcd8"); o.tie = "#24345c"; o.tieStyle = 1; o.tieLen = 52; o.belt = "#1e222b"; o.buckle = "#e2b957"; o.hem = "#232b3a"; l.outfit(o); add(l, {"air_controller"}); }
  { Lib l("c05_astronaut_cmdr", "#e8e8e6"); l.hair(HS::Short, HAIR_GREY);
    auto o = tee("#e8e8e6", "#dfe3e8"); o.patch = "#e0702a"; o.patchX = 30; o.patchY = 52; o.patchW = 16; o.patchH = 26; o.belt = "#2f5a9e"; o.buckle = "#c8ccd2"; o.beltY = 128; l.outfit(o); add(l, {"astronaut_cmdr"}); }
  { Lib l("c06_ship_captain", "#1c2b4e"); l.hair(HS::Short, HAIR_GREY).facial(Beard::Full, Mo::None, HAIR_GREY);
    l.hat(peaked("#1c2b4e", "#d9ae4a", "#e2b957", "#0f1730"));
    auto o = suit("#1c2b4e", "#eef0f2", "#1a2238", "#e2b957", 4, ""); o.btnY = 66; o.btnDY = 21; l.outfit(o); add(l, {"ship_captain"}); }
  { Lib l("c07_lighthouse_keeper", "#d9b23a"); l.hair(HS::Short, HAIR_GREY).facial(Beard::Full, Mo::None, HAIR_GREY);
    l.hat(beanie("#1f4a52", "#163a42", true));
    auto o = tee("#d9b23a", "#24345c"); o.pattern = 6; o.pcol = "#24345c"; o.pstep = 15; o.hem = "#c49a2a"; l.outfit(o); add(l, {"lighthouse_keeper"}); }
  { Lib l("c08_deep_diver_tech", "#3a414a"); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Stubble, Mo::None, HAIR_DARK);
    auto o = tee("#3a414a", "#2c323a"); o.harness = "#e2b238"; o.belt = "#1c2027"; o.buckle = "#e2b957"; o.hem = "#2b3038"; l.outfit(o); add(l, {"deep_diver_tech"}); }
  { Lib l("c09_fisherman_old", "#3f6b4a"); l.hair(HS::Short, HAIR_WHITE).facial(Beard::Full, Mo::None, HAIR_WHITE);
    l.hat(beanie("#a8322c", "#85241f", true));
    l.outfit(knit("#3f6b4a", "#f1efe6", "#233d2e", 3, "#2f5f9e", 26)); add(l, {"fisherman_old"}); }
  { Lib l("c10_coast_guard", "#d96a2a"); l.hair(HS::Short, HAIR_DARK);
    l.hat(peaked("#1f2f55", "#d9ae4a", "#e2b957", "#0f1730"));
    auto o = tee("#d96a2a"); o.collar = 1; o.shirt = "#1f2f55"; o.vEnd = 46; o.buttons = "#1f2f55"; o.nButtons = 2; o.btnY = 88; o.btnDY = 30; o.btnX = 0; o.placket = true; o.hem = "#1f2f55"; l.outfit(o); add(l, {"coast_guard"}); }

  // ---------------------------------------------------------------- 11-20: medicine and science
  { Lib l("c11_surgeon_chief", "#f0eee8"); l.hair(HS::Short, HAIR_GREY).glasses("#1a1a20", 27, 5.2, true);
    l.outfit(labcoat("#2f8f8f", "#9a9a98")); add(l, {"surgeon_chief"}); }
  { Lib l("c12_doctor_female", "#f0eee8"); l.hair(HS::Bob, HAIR_BROWN).glasses("#b83a3a", 27, 5.2);
    auto o = labcoat("#3f9a9a", "#b0b0ac"); o.hem = ""; l.outfit(o); add(l, {"doctor_female"}); }
  { Lib l("c13_paramedic_male", "#2f6fa8"); l.hair(HS::Short, HAIR_DARK);
    l.hat(peaked("#1f2f55", "#d9ae4a", "#e2b957", "#111a30"));
    auto o = tee("#2f6fa8"); o.collar = 1; o.shirt = "#1f2f55"; o.vEnd = 44; o.patch = "#d9482e"; o.patchX = 28; o.patchY = 46; o.patchW = 14; o.patchH = 24; o.belt = "#1b2230"; o.buckle = "#c8ccd2"; o.hem = "#1f2f55"; l.outfit(o); add(l, {"paramedic_male"}); }
  { Lib l("c14_nurse_head", "#3a8f8f"); l.hair(HS::Bun, HAIR_BROWN);
    auto o = tee("#3a8f8f"); o.collar = 1; o.shirt = "#f2f1ec"; o.vEnd = 34; o.apron = "#f2f1ec"; o.apronTop = 22; o.apronW = 30; o.belt = "#f2f1ec"; o.buckle = ""; o.beltY = 146; l.outfit(o);
    l.skirt("#3a8f8f", 162, "#f2f1ec"); add(l, {"nurse_head"}); }
  { Lib l("c15_firefighter_capt", "#3a3d48"); l.hair(HS::Short, HAIR_DARK).facial(Beard::None, Mo::Thick, HAIR_BLACK);
    l.hat(peaked("#b62f2a", "#2a2a30", "#e2b957", "#1c1c24"));
    auto o = suit("#3a3d48", "#f1efe8", "#22242c", "#e2b957", 3, ""); o.reflect = true; o.reflectCol = "#b62f2a"; o.reflectY = 118; l.outfit(o); add(l, {"firefighter_capt"}); }
  { Lib l("c16_rescue_climber", "#343946"); l.hair(HS::Short, HAIR_DARK);
    l.hat(beanie("#c1382c", "#992a21", true));
    l.outfit(knit("#343946", "#e07a2a", "#20242c", 3, "", 44)); add(l, {"rescue_climber"}); }
  { Lib l("c17_pharmacist", "#f0eee8"); l.hair(HS::Short, HAIR_BLACK).glasses("#1a1a20", 27, 5.2);
    auto o = labcoat("#9fd8c0", "#8f8f8c"); o.hem = "#2a2e38"; l.outfit(o); add(l, {"pharmacist"}); }
  { Lib l("c18_lab_virologist", "#f0eee8"); l.hair(HS::Short, HAIR_BLACK).glasses("#1a1a20", 26, 6.0, true);
    auto o = labcoat("#2f9a8f", "#8f8f8c"); o.hem = "#2a2e38"; l.outfit(o); add(l, {"lab_virologist"}); }
  { Lib l("c19_dentist", "#8fc0dc"); l.hair(HS::Short, HAIR_BROWN).glasses("#1a1a20", 27, 5.2);
    auto o = tee("#8fc0dc", "#7fb2cf"); o.chestPocket = true; o.hem = "#2a3440"; o.hemY = 0.90; l.outfit(o); add(l, {"dentist"}); }
  { Lib l("c20_psychiatrist", "#6f5a44"); l.hair(HS::Bald, HAIR_GREY).tufts(HAIR_GREY, 1.35).glasses("#1a1a20", 27, 5.2).facial(Beard::Full, Mo::Thick, HAIR_GREY);
    auto o = suit("#6f5a44", "#f1efe8", "", "#4f3f30", 3, ""); o.tie = "#b8322e"; o.tieStyle = 2; o.buttons = "#3f3226"; o.btnY = 80; o.btnDY = 24; l.outfit(o); add(l, {"psychiatrist"}); }

  // ---------------------------------------------------------------- 21-30: uniform and law
  { Lib l("c21_police_chief", "#22345a"); l.hair(HS::Short, HAIR_GREY).facial(Beard::None, Mo::Thick, HAIR_GREY);
    l.hat(peaked("#1c2b4e", "#d9ae4a", "#e2b957", "#0f1730"));
    auto o = uni("#22345a", "#22345a", "#1a2745"); o.patch = "#e2b957"; o.patchKind = 1; o.patchX = 31; o.patchY = 48; o.belt = "#161c2c"; o.buckle = "#e2b957"; l.outfit(o); add(l, {"police_chief"}); }
  { Lib l("c22_detective_noir", "#8a7a58"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Stubble, Mo::None, HAIR_BROWN);
    auto o = suit("#8a7a58", "#f1efe8", "#b8322e", "#4f4434", 3, ""); o.buttons = "#3f3628"; o.btnR = 4.0; l.outfit(o); add(l, {"detective_noir"}); }
  { Lib l("c23_traffic_cop", "#9fbfdc"); l.hair(HS::Short, HAIR_DARK).glasses("#1a1a20", 27, 5.6, true);
    l.hat(peaked("#1c2b4e", "#d9ae4a", "#e2b957", "#0f1730"));
    auto o = uni("#9fbfdc", "#9fbfdc", "#1f2f55"); o.belt = "#1e222b"; o.buckle = "#c8ccd2"; o.hem = "#1f2f55"; l.outfit(o); add(l, {"traffic_cop"}); }
  { Lib l("c24_army_general", "#56613f"); l.hair(HS::Bald, HAIR_GREY).tufts(HAIR_WHITE, 1.1).facial(Beard::None, Mo::Thick, HAIR_GREY);
    l.hat(peaked("#4e5a36", "#d9ae4a", "#e2b957", "#2c3420"));
    auto o = uni("#56613f", "#56613f", "#2c3420"); o.buttons = "#e2b957"; o.nButtons = 4; o.btnY = 66; o.btnDY = 20; o.btnX = 0; o.btnR = 4.0; o.belt = "#2c3024"; o.buckle = "#e2b957"; l.outfit(o); add(l, {"army_general"}); }
  { Lib l("c25_soldier_young", "#5a6a42"); l.hair(HS::Short, HAIR_DARK);
    l.hat(helmet("#3f5a36"));
    auto o = tee("#5a6a42", "#4a5a36"); o.belt = "#252a22"; o.buckle = "#c8ccd2"; l.outfit(o); add(l, {"soldier_young"}); }
  { Lib l("c26_judge_senior", "#1c1c24"); l.hair(HS::Bald, HAIR_GREY).tufts(HAIR_GREY, 1.15).glasses("#1a1a20", 27, 5.2).facial(Beard::None, Mo::Thick, HAIR_GREY);
    auto o = tee("#1c1c24"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 40; o.buttons = "#3a3a44"; o.nButtons = 4; o.btnY = 78; o.btnDY = 22; o.btnX = 0; o.btnR = 4.0; o.placket = true; l.outfit(o); add(l, {"judge_senior"}); }
  { Lib l("c27_lawyer_sharp", "#1e1f28"); l.hair(HS::Bob, HAIR_BROWN).glasses("#1a1a20", 26, 6.0, true);
    auto o = tee("#1e1f28"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 42; o.buttons = "#b9bcc4"; o.nButtons = 2; o.btnY = 82; o.btnDY = 26; o.btnX = 0; o.btnR = 4.0; o.placket = true; l.outfit(o);
    l.skirt("#1e1f28", 160); add(l, {"lawyer_sharp"}); }
  { Lib l("c28_prison_guard", "#6f7f90"); l.hair(HS::Short, HAIR_DARK);
    l.hat(peaked("#141c30", "#26324a", "#3a4660", "#0e1524", false));
    auto o = tee("#6f7f90", "#5f6e7e"); o.belt = "#181c26"; o.buckle = "#c8ccd2"; o.hem = "#1f2a40"; l.outfit(o); add(l, {"prison_guard"}); }
  { Lib l("c29_spy_agent", "#1a1a22"); l.hair(HS::Short, HAIR_DARK).glasses("#1a1a20", 27, 5.6, true);
    auto o = suit("#1a1a22", "#f1efe8", "#14141a", "#2a2a34", 2, ""); o.buttons = "#2f2f3a"; o.btnR = 4.2; l.outfit(o); add(l, {"spy_agent"}); }
  { Lib l("c30_security_guard", "#3f5f80"); l.hair(HS::Short, HAIR_DARK).facial(Beard::Goatee, Mo::Thick, HAIR_BLACK);
    auto o = uni("#3f5f80", "#3f5f80", "#1c2534"); o.patch = "#e2b957"; o.patchKind = 1; o.patchX = 30; o.patchY = 48; o.belt = "#1c222c"; o.buckle = "#e2b957"; l.outfit(o); add(l, {"security_guard"}); }

  // ---------------------------------------------------------------- 31-40: thinkers and makers
  { Lib l("c31_professor_einstein", "#6e6558"); l.hair(HS::Wild, HAIR_WHITE, 1.05).glasses("#1a1a20", 27, 5.2).facial(Beard::None, Mo::Thick, HAIR_GREY);
    l.outfit(knit("#6e6558", "#f1efe8", "#4a4238", 0, "", 34)); add(l, {"professor_einstein"}); }
  { Lib l("c32_nasa_director", "#c9b896"); l.hair(HS::Short, HAIR_GREY).glasses("#1a1a20", 26, 6.0, true);
    auto o = suit("#c9b896", "#f1efe8", "#24345c", "#7a6a50", 4, "#2a2620"); o.buttons = "#5a4c36"; o.btnY = 70; o.btnDY = 20; o.btnX = 0; o.btnR = 3.8; l.outfit(o); add(l, {"nasa_director"}); }
  { Lib l("c33_chemist_woman", "#f0eee8"); l.hair(HS::Bob, HAIR_AUBURN).glasses("#1a1a20", 27, 5.2);
    auto o = labcoat("#b9a3d0", "#9a9a98"); o.hem = "#1f4a55"; o.hemY = 0.93; l.outfit(o); add(l, {"chemist_woman"}); }
  { Lib l("c34_coder_hoodie", "#33415e"); l.hair(HS::Fringe, HAIR_BLACK).glasses("#1a1a20", 26, 6.0, true);
    auto o = tee("#33415e", "#f1efe8"); o.kangaroo = true; o.hem = "#2f5fa8"; o.hemY = 0.90; l.outfit(o); add(l, {"coder_hoodie"}); }
  { Lib l("c35_electrician", "#2f68ad"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(hardhat("#e6b83c", "#c99a2a"));
    auto o = tee("#2f68ad", "#274f85"); o.buttons = "#1f3f6a"; o.nButtons = 2; o.btnY = 86; o.btnDY = 26; o.btnX = 0; o.belt = "#1b2230"; o.buckle = "#e2b957"; l.outfit(o); add(l, {"electrician"}); }
  { Lib l("c36_mechanic_garage", "#2f5f86"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Stubble, Mo::None, HAIR_DARK);
    l.hat(beanie("#b3362c", "#8a2720", true));
    auto o = tee("#2f5f86", "#244a6c"); o.patch = "#d03a2c"; o.patchX = 28; o.patchY = 46; o.patchW = 18; o.patchH = 26; o.buttons = "#1c3a58"; o.nButtons = 2; o.btnY = 88; o.btnDY = 28; o.btnX = 0; o.hem = "#1a222e"; l.outfit(o); add(l, {"mechanic_garage"}); }
  { Lib l("c37_architect", "#7f858c"); l.hair(HS::Short, HAIR_BLACK).glasses("#1a1a20", 27, 5.2);
    auto o = suit("#7f858c", "#f1efe8", "#22262e", "#3f444c", 2, "#23262e"); o.btnY = 82; o.btnDY = 26; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"architect"}); }
  { Lib l("c38_archaeologist", "#9a8760"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Stubble, Mo::None, HAIR_BROWN);
    l.hat(wideBrim("#8a6a42", "#7a5a36", "#3a2c1e", 58, 168));
    auto o = suit("#9a8760", "#f1efe8", "#2c2a26", "#4a4234", 3, "#2a2620"); o.buttons = "#3f3628"; l.outfit(o); add(l, {"archaeologist"}); }
  { Lib l("c39_astronomer", "#33415e"); l.hair(HS::Short, HAIR_GREYBROWN).glasses("#1a1a20", 27, 5.2);
    auto o = tee("#33415e"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 38; o.tie = "#1c2534"; o.tieStyle = 1; o.tieLen = 46; o.hem = "#232b40"; l.outfit(o); add(l, {"astronomer"}); }
  { Lib l("c40_nuclear_tech", "#bfc94a"); l.hair(HS::Short, HAIR_BLACK).glasses("#1a1a20", 26, 6.0, true);
    auto o = tee("#bfc94a", "#a8b23c"); o.buttons = "#5a6320"; o.nButtons = 2; o.btnY = 84; o.btnDY = 26; o.btnX = 0; o.belt = "#252a22"; o.buckle = "#c8ccd2"; o.hem = "#2a2e26"; l.outfit(o); add(l, {"nuclear_tech"}); }

  // ---------------------------------------------------------------- 41-50: the wrong side of town
  { Lib l("c41_bank_robber", "#f0ede6"); l.hair(HS::Short, HAIR_BLACK);
    l.hat(beanie("#1c1c24", "#2a2a34", true));
    auto o = tee("#f0ede6", "#f0ede6"); o.pattern = 1; o.pcol = "#23232b"; o.pstep = 40; o.hem = "#1c1c24"; l.outfit(o); add(l, {"bank_robber"}); }
  { Lib l("c42_con_artist", "#4a3358"); l.hair(HS::Side, HAIR_BROWN).facial(Beard::None, Mo::Regular, HAIR_BLACK);
    auto o = suit("#4a3358", "#f1efe8", "#b8322e", "#2a2036", 3, "#241c2e"); o.pattern = 4; o.pcol = "#8a6aa0"; o.pstep = 13; o.buttons = "#b9a3d0"; o.btnR = 3.8; l.outfit(o); add(l, {"con_artist"}); }
  { Lib l("c43_mafia_don", "#191920"); l.hair(HS::Short, HAIR_BLACK).glasses("#15151b", 27, 5.6, true).facial(Beard::None, Mo::Handlebar, HAIR_BLACK);
    l.outfit(suit("#191920", "#f1efe8", "#c0392b", "#e2b957", 3, "")); add(l, {"mafia_don"}); }
  { Lib l("c44_hacker_beanie", "#20222c"); l.hair(HS::Short, HAIR_BLACK);
    l.hat(beanie("#1c1e26", "#2c2f3a", true));
    auto o = tee("#20222c", "#f1efe8"); o.kangaroo = true; o.hem = "#15171f"; o.hemY = 0.90; l.outfit(o); add(l, {"hacker_beanie"}); }
  { Lib l("c45_pickpocket", "#6e6658"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(flatcap("#6b4a2f"));
    auto o = suit("#6e6658", "#f1efe8", "", "#3f3a30", 2, "#2a2620"); o.buttons = "#3a352c"; o.btnY = 82; o.btnDY = 26; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"pickpocket"}); }
  { Lib l("c46_smuggler_dock", "#2f4a3c"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Full, Mo::None, HAIR_BEARD_DARK);
    l.hat(beanie("#3f6b4a", "#2a4d34", true));
    auto o = suit("#2f4a3c", "#f1efe8", "#1c2a24", "#3f4a3c", 3, "#1e2a24"); o.buttons = "#26382e"; l.outfit(o); add(l, {"smuggler_dock"}); }
  { Lib l("c47_prisoner_orange", "#e06d28"); l.hair(HS::Short, HAIR_DARK).facial(Beard::Stubble, Mo::None, HAIR_DARK);
    auto o = tee("#e06d28", "#cc5e1e"); o.chestPocket = true; o.belt = "#b9541c"; o.buckle = ""; o.beltY = 142; o.hem = "#c65a1e"; l.outfit(o); add(l, {"prisoner_orange"}); }
  { Lib l("c48_suspicious_stranger", "#1e1f28"); l.hair(HS::Short, HAIR_BLACK);
    auto o = suit("#1e1f28", "#f1efe8", "", "#2f303c", 2, "#15161d"); o.tie = "#b8322e"; o.tieStyle = 4; o.buttons = "#2f303c"; o.btnY = 86; o.btnDY = 24; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"suspicious_stranger"}); }
  { Lib l("c49_jewel_thief", "#1c1c24"); l.hair(HS::Bob, HAIR_BLACK).glasses("#15151b", 26, 5.8, true);
    auto o = tee("#1c1c24"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 26; o.buttons = "#e2b957"; o.nButtons = 2; o.btnY = 72; o.btnDY = 24; o.btnX = 0; o.belt = "#b83232"; o.buckle = "#e2b957"; o.beltY = 114; o.beltH = 12; l.outfit(o); add(l, {"jewel_thief"}); }
  { Lib l("c50_bounty_hunter", "#6e5038"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Full, Mo::None, HAIR_BEARD_DARK);
    l.hat(wideBrim("#5a3c24", "#4a2e1c", "#2c1e12", 58, 172));
    auto o = suit("#6e5038", "#f1efe8", "#2c2420", "#e2b957", 3, "#241c18"); o.buttons = "#2c241c"; l.outfit(o); add(l, {"bounty_hunter"}); }

  // ---------------------------------------------------------------- 51-60: money, news and the office
  { Lib l("c51_ceo_billionaire", "#1c1d24"); l.hair(HS::Short, HAIR_BLACK);
    auto o = suit("#1c1d24", "#f1efe8", "", "#2c2d36", 2, "#2f5fa8"); o.buttons = "#2c2d36"; o.btnR = 4.0; l.outfit(o); add(l, {"ceo_billionaire"}); }
  { Lib l("c52_banker_classic", "#22345a"); l.hair(HS::Short, HAIR_DARK).glasses("#d8a93a", 27, 5.2);
    auto o = suit("#22345a", "#f1efe8", "#2f7a4a", "#e2b957", 4, "#161d30"); o.btnY = 68; o.btnDY = 21; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"banker_classic"}); }
  { Lib l("c53_news_anchor", "#22345a"); l.hair(HS::Short, HAIR_BLACK);
    auto o = suit("#22345a", "#f1efe8", "#b8322e", "#2a3550", 2, "#161d30"); o.buttons = "#2a3550"; o.btnR = 4.0; l.outfit(o); add(l, {"news_anchor"}); }
  { Lib l("c54_journalist_field", "#b08a58"); l.hair(HS::Short, HAIR_BROWN);
    auto o = suit("#b08a58", "#f1efe8", "", "#6e5534", 3, "#2a2620"); o.pocket = true; o.chestPocket = true; o.buttons = "#5a4528"; o.btnR = 4.0; l.outfit(o); add(l, {"journalist_field"}); }
  { Lib l("c55_politician_mayor", "#22345a"); l.hair(HS::Short, HAIR_GREY);
    l.outfit(suit("#22345a", "#f1efe8", "#2f5fa8", "#e2b957", 3, "#1a2742")); add(l, {"politician_mayor"}); }
  { Lib l("c56_diplomat_woman", "#6e2433"); l.hair(HS::Bun, HAIR_BROWN);
    auto o = tee("#6e2433"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 34; o.buttons = "#e2b957"; o.nButtons = 2; o.btnY = 78; o.btnDY = 30; o.btnX = 0; o.placket = true; l.outfit(o);
    l.skirt("#6e2433", 200, "", 0.88); add(l, {"diplomat_woman"}); }
  { Lib l("c57_stock_trader", "#9fc4e0"); l.hair(HS::Short, HAIR_BROWN);
    auto o = tee("#9fc4e0", "#9fc4e0"); o.tie = "#e6b83c"; o.tieStyle = 1; o.tieLen = 50; o.susp = "#b8322e"; o.susp2 = "#f1efe8"; o.hem = "#232833"; l.outfit(o); add(l, {"stock_trader"}); }
  { Lib l("c58_hotel_manager", "#5e1f2c"); l.hair(HS::Short, HAIR_BLACK).facial(Beard::None, Mo::Regular, HAIR_BLACK);
    auto o = suit("#5e1f2c", "#f1efe8", "", "#e2b957", 3, "#2a141c"); o.tie = "#1c1c22"; o.tieStyle = 2; l.outfit(o); add(l, {"hotel_manager"}); }
  { Lib l("c59_auctioneer", "#3a3c44"); l.hair(HS::Side, HAIR_GREY).glasses("#1a1a20", 27, 5.2).facial(Beard::None, Mo::Thick, HAIR_GREY);
    auto o = suit("#3a3c44", "#f1efe8", "", "#e2b957", 4, "#22242a"); o.tie = "#b8322e"; o.tieStyle = 2; o.btnY = 70; o.btnDY = 20; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"auctioneer"}); }
  { Lib l("c60_secretary_office", "#d9a630"); l.hair(HS::Bun, HAIR_BROWN).glasses("#1a1a20", 27, 5.2);
    auto o = tee("#d9a630"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 30; o.belt = "#2a211c"; o.buckle = "#e2b957"; o.beltY = 146; l.outfit(o);
    l.skirt("#22324e", 160); add(l, {"secretary_office"}); }

  // ---------------------------------------------------------------- 61-70: trades and shops
  { Lib l("c61_taxi_driver", "#3a3f48"); l.hair(HS::Short, HAIR_BLACK).facial(Beard::None, Mo::Thick, HAIR_BLACK);
    l.hat(flatcap("#1c2740"));
    l.outfit(knit("#3a3f48", "#e6b83c", "#22262e", 3, "", 44)); add(l, {"taxi_driver"}); }
  { Lib l("c62_barber_vintage", "#f0ede6"); l.hair(HS::Side, HAIR_BROWN).facial(Beard::None, Mo::Regular, HAIR_BLACK);
    auto o = tee("#f0ede6", "#f0ede6"); o.pattern = 2; o.pcol = "#c0392b"; o.pstep = 34; o.tie = "#1c1c22"; o.tieStyle = 2; o.belt = "#2a2620"; o.buckle = ""; o.beltY = 146; o.hem = "#1c1c22"; l.outfit(o); add(l, {"barber_vintage"}); }
  { Lib l("c63_baker_master", "#f1efe8"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(toque());
    auto o = tee("#f1efe8"); o.collar = 1; o.shirt = "#f7f5f0"; o.vEnd = 40; o.buttons = "#cfc8b8"; o.nButtons = 3; o.btnY = 78; o.btnDY = 24; o.btnX = 0; o.btnR = 4.0; o.apron = "#e5dcc4"; o.apronTop = 28; o.apronW = 38; l.outfit(o); add(l, {"baker_master"}); }
  { Lib l("c64_butcher_apron", "#eeece7"); l.hair(HS::Short, HAIR_DARK).facial(Beard::Stubble, Mo::None, HAIR_DARK);
    auto o = tee("#eeece7"); o.collar = 1; o.shirt = "#d5d3cc"; o.vEnd = 42; o.buttons = "#a9a69e"; o.nButtons = 3; o.btnY = 72; o.btnDY = 24; o.btnX = 0; o.btnR = 4.0; o.pocket = true; o.apron = "#e9e6de"; o.apronTop = 58; o.apronW = 36; o.hem = "#d9d5c9"; l.outfit(o); add(l, {"butcher_apron"}); }
  { Lib l("c65_barista_cafe", "#e9e4d6"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(beanie("#5a3c28", "#3f291b", true));
    auto o = tee("#e9e4d6", "#e9e4d6"); o.apron = "#2f6b4a"; o.apronTop = 26; o.apronW = 30; o.belt = "#2a2620"; o.buckle = ""; o.beltY = 144; o.hem = "#2f5fa8"; l.outfit(o); add(l, {"barista_cafe"}); }
  { Lib l("c66_waiter_formal", "#1c1c24"); l.hair(HS::Short, HAIR_BLACK);
    auto o = suit("#1c1c24", "#f1efe8", "", "#f1efe8", 3, "#15161d"); o.tie = "#b8322e"; o.tieStyle = 2; o.btnY = 90; o.btnDY = 24; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"waiter_formal"}); }
  { Lib l("c67_librarian_glasses", "#4f7a4f"); l.hair(HS::Bun, HAIR_BROWN).glasses("#1a1a20", 27, 5.2);
    auto o = tee("#4f7a4f"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 30; o.buttons = "#2a3f2b"; o.nButtons = 3; o.btnY = 78; o.btnDY = 22; o.btnX = 0; o.placket = true; l.outfit(o);
    l.skirt("#6b5a48", 262, "", 0.86); add(l, {"librarian_glasses"}); }
  { Lib l("c68_farmer_straw", "#b8402c"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(wideBrim("#d9b45a", "#cfa347", "#b8322e", 56, 176, false, true));
    auto o = tee("#b8402c", "#b8402c"); o.pattern = 3; o.pcol = "#f1e2c8"; o.pcol2 = "#3d6aa8"; o.pstep = 34; o.susp = "#2f5f9e"; o.susp2 = "#f1e8d2"; o.belt = "#22242c"; o.buckle = "#e2b957"; o.beltY = 146; o.hem = "#2f5f9e"; l.outfit(o); add(l, {"farmer_straw"}); }
  { Lib l("c69_plumber_overall", "#c0392b"); l.hair(HS::Short, HAIR_DARK).facial(Beard::None, Mo::Regular, HAIR_BLACK);
    l.hat(baseball("#b8322a", "#8f241e"));
    auto o = tee("#c0392b", "#c0392b"); o.susp = "#2f5f9e"; o.susp2 = "#f1e8d2"; o.belt = "#22242c"; o.buckle = "#e2b957"; o.beltY = 146; o.hem = "#2f5f9e"; l.outfit(o); add(l, {"plumber_overall"}); }
  { Lib l("c70_delivery_courier", "#2f8f5a"); l.hair(HS::Short, HAIR_DARK);
    l.hat(baseball("#2f7a4a", "#245f3a"));
    auto o = tee("#2f8f5a", "#287a4c"); o.patch = "#e6b83c"; o.patchX = 28; o.patchY = 46; o.patchW = 14; o.patchH = 22; o.belt = "#2a2620"; o.buckle = ""; o.beltY = 146; o.hem = "#1c2430"; l.outfit(o); add(l, {"delivery_courier"}); }

  // ---------------------------------------------------------------- 71-80: another age
  { Lib l("c71_victorian_gent", "#1c1c24"); l.hair(HS::Side, HAIR_BLACK).facial(Beard::Mutton, Mo::Handlebar, HAIR_BROWN);
    auto o = suit("#1c1c24", "#f1efe8", "", "#e2b957", 4, "#15161d"); o.tie = "#7a1f24"; o.tieStyle = 2; o.btnY = 68; o.btnDY = 22; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"victorian_gent"}); }
  { Lib l("c72_victorian_lady", "#5e2438"); l.hair(HS::Bun, HAIR_BROWN);
    l.hat(wideBrim("#e2c47a", "#d9b866", "#6e2433", 58, 172, false, true));
    auto o = tee("#5e2438"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 34; o.buttons = "#e2b957"; o.nButtons = 4; o.btnY = 68; o.btnDY = 22; o.btnX = 0; o.btnR = 4.0; o.placket = true; l.outfit(o);
    l.skirt("#5e2438", 268, "", 0.86); add(l, {"victorian_lady"}); }
  { Lib l("c73_explorer_safari", "#b3a074"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::None, Mo::Thick, HAIR_BROWN);
    l.hat(wideBrim("#b8a576", "#a89464", "#5a4a2e", 58, 172));
    auto o = tee("#b3a074", "#b3a074"); o.chestPocket = true; o.pocket = true; o.belt = "#3a2f28"; o.buckle = "#e2b957"; o.beltY = 138; o.hem = "#3a3a30"; l.outfit(o); add(l, {"explorer_safari"}); }
  { Lib l("c74_gold_miner", "#b08a58"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Full, Mo::None, HAIR_BEARD_BROWN);
    l.hat(wideBrim("#7a5a3a", "#6b4a2e", "#4a3220", 54, 168));
    auto o = suit("#b08a58", "#f1efe8", "", "#e2b957", 3, "#2a2620"); o.susp = "#b8322e"; o.susp2 = "#f1e8d2"; o.buttons = "#e2b957"; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"gold_miner"}); }
  { Lib l("c75_train_conductor", "#1c2b4e"); l.hair(HS::Short, HAIR_GREY).facial(Beard::None, Mo::Thick, HAIR_DGREY);
    l.hat(peaked("#1c2b4e", "#d9ae4a", "#e2b957", "#0f1730"));
    auto o = suit("#1c2b4e", "#f1efe8", "", "#e2b957", 4, "#121a2e"); o.tie = "#b8322e"; o.tieStyle = 2; o.btnY = 72; o.btnDY = 21; o.btnX = 0; o.btnR = 4.0; l.outfit(o); add(l, {"train_conductor"}); }
  { Lib l("c76_pirate_captain", "#6e2028"); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Full, Mo::None, HAIR_BLACK);
    l.hat(bandana("#b62f2a", "#f4eef0"));
    auto o = suit("#6e2028", "#f1efe8", "", "#e2b957", 3, "#2a1218"); o.buttons = "#e2b957"; o.belt = "#1c1818"; o.buckle = "#e2b957"; o.beltY = 128; o.beltH = 14; l.outfit(o); add(l, {"pirate_captain"}); }
  { Lib l("c77_alchemist_old", "#4a3560"); l.hair(HS::Wild, HAIR_WHITE, 1.05).glasses("#1a1a20", 27, 5.2).facial(Beard::Full, Mo::None, HAIR_GREY);
    auto o = suit("#4a3560", "#f1efe8", "", "#e2b957", 3, "#2a1e38"); o.buttons = "#e2b957"; o.btnY = 66; o.btnDY = 22; o.btnX = 0; o.belt = "#2a2420"; o.buckle = "#e2b957"; o.beltY = 126; o.beltH = 12; l.outfit(o); add(l, {"alchemist_old"}); }
  { Lib l("c78_cowboy_sheriff", "#8a5a3c"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::None, Mo::Regular, HAIR_BLACK);
    l.hat(wideBrim("#6e4a2e", "#5a3a22", "#3a2616", 56, 170));
    auto o = suit("#8a5a3c", "#f1efe8", "", "#e2b957", 2, "#2f5f9e"); o.buttons = "#e2b957"; o.btnY = 80; o.btnDY = 26; o.btnX = 0; l.outfit(o); add(l, {"cowboy_sheriff"}); }
  { Lib l("c79_reporter_1920s", "#efe6cf"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(flatcap("#6b4a2f"));
    auto o = tee("#efe6cf", "#efe6cf"); o.tie = "#3a2a1c"; o.tieStyle = 1; o.tieLen = 48; o.susp = "#3a2a1c"; o.susp2 = "#c9b896"; o.hem = "#2a2420"; l.outfit(o); add(l, {"reporter_1920s"}); }
  { Lib l("c80_inventor_1900s", "#8a6a48"); l.hair(HS::Wild, HAIR_WHITE, 0.95).glasses("#d8a93a", 27, 5.2);
    auto o = suit("#8a6a48", "#f1efe8", "", "#4a3a28", 3, ""); o.buttons = "#4a3a28"; o.btnR = 4.0; l.outfit(o); add(l, {"inventor_1900s"}); }

  // ---------------------------------------------------------------- 81-90: family and neighbours
  { Lib l("c81_grandpa_warm", "#4f7a4f"); l.hair(HS::Bald, HAIR_GREY).tufts(HAIR_WHITE, 1.15).glasses("#1a1a20", 27, 5.2).facial(Beard::None, Mo::Thick, HAIR_WHITE);
    auto o = tee("#4f7a4f"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 32; o.buttons = "#2a4a2c"; o.nButtons = 3; o.btnY = 78; o.btnDY = 24; o.btnX = 0; o.placket = true; l.outfit(o); add(l, {"grandpa_warm"}); }
  { Lib l("c82_grandma_scarf", "#6e6070"); l.hair(HS::Bald, HAIR_GREY).glasses("#1a1a20", 27, 5.2);
    l.hat(headscarf("#8f5a78", "#f1ecf0"));
    auto o = tee("#6e6070"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 34; o.buttons = "#4f4454"; o.nButtons = 3; o.btnY = 78; o.btnDY = 24; o.btnX = 0; o.placket = true; l.outfit(o);
    l.skirt("#6e6070", 282, "", 0.86); add(l, {"grandma_scarf"}); }
  { Lib l("c83_dad_casual", "#3f6f9e"); l.hair(HS::Short, HAIR_BROWN).facial(Beard::Stubble, Mo::None, HAIR_BROWN);
    auto o = tee("#3f6f9e", "#3f6f9e"); o.buttons = "#2a4f78"; o.nButtons = 2; o.btnY = 86; o.btnDY = 26; o.btnX = 0; o.belt = "#22242c"; o.buckle = "#e2b957"; o.beltY = 146; o.hem = "#27507a"; l.outfit(o); add(l, {"dad_casual"}); }
  { Lib l("c84_mom_warm", "#cf7a4e"); l.hair(HS::Bob, HAIR_BROWN);
    auto o = tee("#cf7a4e"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 26; l.outfit(o);
    l.skirt("#2f6b4f", 158); add(l, {"mom_warm"}); }
  { Lib l("c85_teen_boy_cap", "#cf4b2e"); l.hair(HS::Short, HAIR_BROWN);
    l.hat(baseball("#3f78b8", "#2f5fa0"));
    auto o = tee("#cf4b2e", "#f1efe8"); o.kangaroo = true; o.hem = "#2f5fa8"; o.hemY = 0.90; l.outfit(o); add(l, {"teen_boy_cap"}); }
  { Lib l("c86_teen_girl_ponytail", "#e6b83c"); l.hair(HS::Pony, HAIR_LBROWN);
    auto o = tee("#e6b83c", "#f1efe8"); l.outfit(o);
    l.skirt("#3f6aa8", 128); add(l, {"teen_girl_ponytail"}); }
  { Lib l("c87_kid_boy_curious", "#3f6aa8", 50, 55, 57, 140, 128); l.hair(HS::Fringe, HAIR_BROWN);
    auto o = tee("#3f6aa8", "#3f6aa8"); o.pattern = 1; o.pcol = "#f0ede6"; o.pstep = 34; o.hem = "#2b3340"; o.hemY = 0.90; l.outfit(o); add(l, {"kid_boy_curious"}); }
  { Lib l("c88_kid_girl_pigtails", "#f0b6c4", 50, 55, 57, 140, 128); l.hair(HS::Pigtails, HAIR_BROWN);
    l.outfit(tee("#f0b6c4", "#f0b6c4")); l.skirt("#e88aa0", 92); add(l, {"kid_girl_pigtails"}); }
  { Lib l("c89_college_student", "#7a2f38"); l.hair(HS::Long, HAIR_DARK).glasses("#1a1a20", 27, 5.2);
    auto o = tee("#7a2f38"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 24; o.hem = "#2a2228"; o.hemY = 0.90; l.outfit(o); add(l, {"college_student"}); }
  { Lib l("c90_neighbor_grumpy", "#c9c0a8"); l.hair(HS::Bald, HAIR_GREY).tufts(HAIR_GREY, 1.1).facial(Beard::Full, Mo::Thick, HAIR_GREY);
    auto o = tee("#c9c0a8"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 30; o.buttons = "#8a8270"; o.nButtons = 3; o.btnY = 78; o.btnDY = 24; o.btnX = 0; o.susp = "#6e5038"; o.susp2 = "#c9b896"; o.hem = "#2a2620"; l.outfit(o); add(l, {"neighbor_grumpy"}); }

  // ---------------------------------------------------------------- 91-100: sport, art and the street
  { Lib l("c91_boxer_coach", "#7e8790"); l.hair(HS::Short, HAIR_GREY);
    l.hat(flatcap("#3f4f66"));
    auto o = tee("#7e8790", "#6e7780"); o.towel = true; o.hem = "#22252c"; o.hemY = 0.90; l.outfit(o); add(l, {"boxer_coach"}); }
  { Lib l("c92_marathon_runner", "#2f68ad"); l.hair(HS::Short, HAIR_BLACK);
    l.hat(headband("#c0392b"));
    auto o = tee("#2f68ad", "#2f68ad"); o.patch = "#f0ede6"; o.patchX = 22; o.patchY = 62; o.patchW = 28; o.patchH = 38; o.hem = "#22252c"; o.hemY = 0.90; l.outfit(o); add(l, {"marathon_runner"}); }
  { Lib l("c93_football_referee", "#f0ede6"); l.hair(HS::Short, HAIR_BLACK);
    auto o = tee("#f0ede6", "#23232b"); o.pattern = 2; o.pcol = "#23232b"; o.pstep = 26; o.hem = "#23232b"; o.hemY = 0.88; l.outfit(o); add(l, {"football_referee"}); }
  { Lib l("c94_mountaineer", "#c0392b"); l.hair(HS::Short, HAIR_BROWN).glasses("#15151b", 27, 5.6, true).facial(Beard::Full, Mo::None, HAIR_BEARD_DARK);
    l.hat(beanie("#2f5fa8", "", true));
    auto o = tee("#c0392b", "#e6b83c"); o.collar = 1; o.shirt = "#e6b83c"; o.vEnd = 38; o.quilt = true; o.quiltStep = 30; o.buttons = "#7a1f1a"; o.nButtons = 3; o.btnY = 78; o.btnDY = 22; o.btnX = 0; o.placket = true; o.hem = "#2a2620"; l.outfit(o); add(l, {"mountaineer"}); }
  { Lib l("c95_painter_artist", "#f0ede6"); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Goatee, Mo::Thick, HAIR_BLACK);
    l.hat(beret("#1c1c24"));
    auto o = tee("#f0ede6", "#f0ede6"); o.pattern = 1; o.pcol = "#31456e"; o.pstep = 34; o.tie = "#c0392b"; o.tieStyle = 4; o.hem = "#23232b"; o.hemY = 0.88; l.outfit(o); add(l, {"painter_artist"}); }
  { Lib l("c96_musician_jazz", "#4a3560"); l.hair(HS::Short, HAIR_BLACK).glasses("#15151b", 27, 5.6, true);
    auto o = suit("#4a3560", "#f1efe8", "#e6b83c", "#e2b957", 2, "#2a1e38"); o.tieLen = 42; o.btnY = 80; o.btnDY = 26; l.outfit(o); add(l, {"musician_jazz"}); }
  { Lib l("c97_film_director", "#7a7250"); l.hair(HS::Short, HAIR_BROWN).glasses("#1a1a20", 26, 6.0, true).facial(Beard::Full, Mo::None, HAIR_BEARD_BROWN);
    l.hat(beret("#1c1c24"));
    auto o = suit("#7a7250", "#f1efe8", "", "#4f4a34", 3, "#2a2620"); o.buttons = "#3a3626"; o.btnR = 4.0; l.outfit(o); add(l, {"film_director"}); }
  { Lib l("c98_tourist_camera", "#2f9a94"); l.hair(HS::Short, HAIR_BROWN).glasses("#15151b", 27, 5.6, true);
    l.hat(wideBrim("#e2c47a", "#d9b866", "#2f5fa8", 56, 172, false, true));
    auto o = tee("#2f9a94", "#2f9a94"); o.pattern = 5; o.pcol = "#f0ede6"; o.pstep = 20; o.hem = "#22303e"; o.hemY = 0.90; l.outfit(o); add(l, {"tourist_camera"}); }
  { Lib l("c99_shopper_woman", "#e08a72"); l.hair(HS::Bob, HAIR_BROWN);
    auto o = tee("#e08a72"); o.collar = 1; o.shirt = "#f1efe8"; o.vEnd = 30; o.tie = "#f1efe8"; o.tieStyle = 4; l.outfit(o);
    l.skirt("#2f6b4f", 158); add(l, {"shopper_woman"}); }
  { Lib l("c100_commuter_man", "#6c7178"); l.hair(HS::Short, HAIR_BLACK);
    auto o = suit("#6c7178", "#f1efe8", "#3f6ab0", "#4a4f56", 3, "#23262e"); o.buttons = "#3f444a"; o.btnR = 4.0; l.outfit(o); add(l, {"commuter_man"}); }

  // ---------------------------------------------------------------- Kamal: five Egyptian people for the short "Kamal"
  // Kamal now: a tired man in his forties, salt-and-pepper hair, stubble, a worn olive cardigan.
  { Lib l("kamal", "#c68c61", 58, 66, 71, 186, 228); l.hair(HS::Short, HAIR_GREYBROWN).facial(Beard::Stubble, Mo::Regular, HAIR_BEARD_DARK, &HAIR_DGREY);
    l.face(28, 2, 1.0, -4, 4);
    auto o = knit("#5d4a38", "#cdb58c", "#8c7450", 3, "#292c38", 34); o.pattern = 4; o.pcol = "#46382b"; o.pstep = 17; o.pocket = true; o.chestPocket = true; o.belt = "#3a2e24"; o.buckle = "#b08a3c"; o.beltY = 150; l.outfit(o); add(l, {"kamal"}); }
  // Kamal in the warm memory: younger, clean-shaven, a bright teal cardigan over cream.
  { Lib l("kamal_young", "#cb9367", 55, 62, 64, 186, 234); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Stubble, Mo::None, HAIR_BLACK);
    l.face(29, 2, 1.08, -9, 3);
    auto o = knit("#357c8c", "#f3e8d0", "#d9b46a", 3, "#263445", 36); o.pocket = true; o.chestPocket = true; l.outfit(o); add(l, {"kamal_young"}); }
  // The merchant: tall and slim, a dark plum coat with gold buttons, gold spectacles, a neat goatee.
  { Lib l("merchant", "#c9a585", 48, 54, 58, 190, 246); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Goatee, Mo::Regular, HAIR_BLACK).glasses("#c9a24a", 25, 3.6);
    l.face(30, 1, 1.0, -5, 2);
    auto o = suit("#241a34", "#ece2ca", "#a07c34", "#d4ac52", 4, "#150f1f"); o.pattern = 4; o.pcol = "#3b2d54"; o.pstep = 18; o.pocket = true; o.belt = "#150f1f"; o.buckle = "#d4ac52"; o.beltY = 142; l.outfit(o); add(l, {"merchant"}); }
  // The daughter: long dark hair, a peach dotted blouse, blue jeans.
  { Lib l("daughter", "#d39b6e", 46, 56, 67, 226, 208); l.c.body.cr = 0.8; l.c.body.ch = 0.08; l.hair(HS::Long, HAIR_DARK);
    l.face(29, 3, 1.14, -9, 3);
    auto o = tee("#d98b70", "#f6e8cf", "#35506a"); o.pattern = 5; o.pcol = "#f2c2aa"; o.pstep = 22; l.outfit(o); add(l, {"daughter"}); }
  // The wife: a warm bun, a deep teal cardigan and a long terracotta skirt.
  { Lib l("wife", "#c98e65", 52, 66, 78, 218, 212); l.c.body.cr = 0.8; l.c.body.ch = 0.1; l.hair(HS::Bun, HAIR_BROWN);
    l.face(29, 2, 1.08, -8, 4);
    auto o = knit("#2f7f79", "#f0e5c9", "#d9b25a", 3, "#7a3d34", 30); o.pocket = true; l.outfit(o);
    l.skirt("#9c4a3a", 152, "", 1.02); add(l, {"wife"}); }

  // ---------------------------------------------------------------- Barbados 1994: two island teams, coaches and a fan
  // Barbados kit: royal blue with yellow trim. Grenada kit: red with green trim.
  { Lib l("bar_def", "#8d5a3b", 56, 62, 66, 186, 234); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Stubble, Mo::Regular, HAIR_BLACK);
    l.face(29, 1, 1.05, -6, 2);
    auto o = tee("#1f57c3", "#1f57c3"); o.collar = 2; o.pattern = 2; o.pcol = "#f7c948"; o.pstep = 22; l.outfit(o); add(l, {"bar_def"}); }
  { Lib l("bar_cap", "#7a4a30", 58, 66, 71, 188, 232); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Stubble, Mo::Regular, HAIR_BEARD_DARK);
    l.face(30, 1, 1.0, -7, 1);
    auto o = tee("#1f57c3", "#1f57c3"); o.collar = 2; o.pattern = 2; o.pcol = "#f7c948"; o.pstep = 22; l.outfit(o); add(l, {"bar_cap"}); }
  { Lib l("bar_out1", "#a56b45", 55, 61, 65, 185, 236); l.hair(HS::Fringe, HAIR_DARK);
    l.face(29, 2, 1.06, -5, 3);
    auto o = tee("#1f57c3", "#1f57c3"); o.collar = 2; o.pattern = 2; o.pcol = "#f7c948"; o.pstep = 22; l.outfit(o); add(l, {"bar_out1"}); }
  { Lib l("bar_out2", "#6e4228", 56, 62, 66, 187, 233); l.hair(HS::Wild, HAIR_BLACK);
    l.face(28, 1, 1.04, -6, 2);
    auto o = tee("#1f57c3", "#1f57c3"); o.collar = 2; o.pattern = 2; o.pcol = "#f7c948"; o.pstep = 22; l.outfit(o); add(l, {"bar_out2"}); }
  { Lib l("bar_keep", "#96603c", 57, 63, 67, 186, 234); l.hair(HS::Short, HAIR_BROWN);
    l.face(29, 1, 1.05, -6, 2);
    auto o = tee("#f7c948", "#f7c948"); o.collar = 2; o.pattern = 2; o.pcol = "#1f57c3"; o.pstep = 30; l.outfit(o); add(l, {"bar_keep"}); }
  { Lib l("gre_stk", "#96603c", 55, 61, 65, 185, 236); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Stubble, Mo::None, HAIR_BLACK);
    l.face(29, 2, 1.06, -5, 3);
    auto o = tee("#cf1f2e", "#cf1f2e"); o.collar = 2; o.pattern = 2; o.pcol = "#1e9e4f"; o.pstep = 22; l.outfit(o); add(l, {"gre_stk"}); }
  { Lib l("gre_out1", "#7a4a30", 56, 62, 66, 186, 234); l.hair(HS::Fringe, HAIR_BLACK);
    l.face(28, 1, 1.05, -6, 2);
    auto o = tee("#cf1f2e", "#cf1f2e"); o.collar = 2; o.pattern = 2; o.pcol = "#1e9e4f"; o.pstep = 22; l.outfit(o); add(l, {"gre_out1"}); }
  { Lib l("gre_out2", "#a56b45", 55, 61, 65, 184, 235); l.hair(HS::Wild, HAIR_DARK);
    l.face(29, 2, 1.04, -5, 3);
    auto o = tee("#cf1f2e", "#cf1f2e"); o.collar = 2; o.pattern = 2; o.pcol = "#1e9e4f"; o.pstep = 22; l.outfit(o); add(l, {"gre_out2"}); }
  { Lib l("gre_keep", "#6e4228", 57, 63, 67, 187, 233); l.hair(HS::Short, HAIR_BLACK);
    l.face(29, 1, 1.05, -6, 2);
    auto o = tee("#1e9e4f", "#1e9e4f"); o.collar = 2; o.pattern = 2; o.pcol = "#cf1f2e"; o.pstep = 30; l.outfit(o); add(l, {"gre_keep"}); }
  { Lib l("bar_coach", "#8d5a3b", 58, 64, 68, 184, 228); l.hair(HS::Short, HAIR_GREY).facial(Beard::Stubble, Mo::Regular, HAIR_GREY);
    l.face(30, 0, 1.0, -8, 1);
    auto o = suit("#22345e", "#e8e4d4", "", "#c9a24a", 2, "#1a2030"); l.outfit(o); add(l, {"bar_coach"}); }
  { Lib l("gre_coach", "#7a4a30", 56, 62, 66, 185, 230); l.hair(HS::Short, HAIR_BLACK).facial(Beard::Goatee, Mo::Regular, HAIR_BLACK);
    l.face(29, 1, 1.05, -6, 2);
    auto o = suit("#7a1f28", "#e8dcd0", "", "#d4ac52", 2, "#2a1014"); l.outfit(o); add(l, {"gre_coach"}); }
  { Lib l("fan_man", "#96603c", 56, 62, 66, 183, 228); l.hair(HS::Short, HAIR_BROWN);
    l.face(29, 1, 1.05, -5, 3);
    auto o = tee("#d9d2c0", "#d9d2c0"); o.collar = 2; o.hem = "#3a4152"; l.outfit(o); add(l, {"fan_man"}); }
  return m;
}
}  // namespace rk::people