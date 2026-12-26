#include "kit.h"
using namespace rk;

namespace {

using W = std::shared_ptr<World>;

constexpr double D_shopOpen = 2.180, D_fifty = 1.920, D_merchantWarn = 3.390, D_kamalChoice = 2.690;
constexpr double D_merchantAsk = 1.980, D_kamalSilent = 1.240, D_signLeave = 0.920, D_payDebts = 0.870;
constexpr double D_sleep = 1.340, D_daughterArrives = 2.070, D_daughterAsk = 3.430, D_kamalLooks = 1.450;
constexpr double D_emptyMind = 1.760, D_runRain = 1.350, D_bangDoor = 1.850, D_plead = 2.480;
constexpr double D_tooLate = 2.420, D_whoBought = 1.040, D_goldWoman = 2.040, D_homeReturn = 1.280;
constexpr double D_firstLook = 1.500, D_emptyWrist = 2.320, D_youBought = 1.690, D_wifeTruth = 2.600;
constexpr double D_whatDidISay = 1.150, D_sheSaid = 1.460, D_memory = 2.420, D_loop = 0.376;
constexpr double TAU = 2.0 * PI;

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

void stroked(Canvas& c, const std::function<void()>& path, Paint stroke, double lw) {
  c.beginPath();
  path();
  c.strokeStyle(stroke);
  c.lineWidth(lw);
  c.lineJoin("round");
  c.lineCap("round");
  c.stroke();
}

void text(Canvas& c, const std::string& s, double x, double y, double size, const std::string& col, const std::string& font = "BarlowCondensed-ExtraBold", const std::string& align = "center") {
  c.font(font, size);
  c.textAlign(align);
  c.textBaseline("middle");
  c.fillStyle(col);
  c.fillText(s, x, y);
}

Tex signTex(const std::string& title, const std::string& sub, const std::string& bg = "#19131f", const std::string& fg = "#f7d48a", const std::string& accent = "#c7833e") {
  return tex(1024, 360, [=](Canvas& c) {
    c.fillStyle(bg);
    c.fillRect(0, 0, 1024, 360);
    c.strokeStyle(accent);
    c.lineWidth(16);
    c.beginPath();
    c.roundRect(18, 18, 988, 324, 38);
    c.stroke();
    c.lineWidth(4);
    c.beginPath();
    c.roundRect(38, 38, 948, 284, 24);
    c.stroke();
    for (int i = 0; i < 15; i++) {
      double x = 72 + i * (880.0 / 14);
      for (double y : {54.0, 306.0}) {
        c.beginPath();
        c.arc(x, y, 7.5, 0, TAU);
        c.fillStyle((i % 2) ? fg : accent);
        c.fill();
      }
    }
    c.shadow(Rgba(accent), 22);
    text(c, title, 512, sub.empty() ? 178 : 152, sub.empty() ? 126 : 118, fg, "ArchivoBlack-Regular");
    c.shadow(Rgba(0, 0, 0, 0), 0);
    if (!sub.empty()) {
      c.letterSpacing(5);
      text(c, sub, 512, 270, 52, accent);
      c.letterSpacing(0);
    }
  });
}

Tex smallTagTex(const std::string& big, const std::string& small, const std::string& bg, const std::string& fg) {
  return tex(512, 300, [=](Canvas& c) {
    c.fillStyle(bg);
    c.fillRect(0, 0, 512, 300);
    c.strokeStyle(fg);
    c.lineWidth(10);
    c.beginPath();
    c.roundRect(14, 14, 484, 272, 26);
    c.stroke();
    text(c, big, 256, 125, 104, fg, "ArchivoBlack-Regular");
    text(c, small, 256, 225, 42, "#f4e4c2", "BarlowCondensed-ExtraBold");
  });
}

Tex contractTex() {
  return tex(640, 440, [](Canvas& c) {
    c.fillStyle("#eee0bd");
    c.fillRect(0, 0, 640, 440);
    c.strokeStyle("#7b5a3a");
    c.lineWidth(8);
    c.strokeRect(8, 8, 624, 424);
    c.fillStyle("rgba(122,82,46,.14)");
    c.fillRect(22, 22, 596, 72);
    text(c, "MEMORY SALE", 320, 58, 54, "#3a241c", "ArchivoBlack-Regular");
    c.strokeStyle("#7b5a3a");
    c.lineWidth(2);
    for (int i = 0; i < 5; i++) {
      c.beginPath();
      c.moveTo(52, 135 + i * 45);
      c.lineTo(588, 135 + i * 45);
      c.stroke();
    }
    text(c, "ONE DAY", 150, 134, 34, "#3a241c", "BarlowCondensed-ExtraBold");
    text(c, "50,000 EGP", 440, 224, 34, "#9a2b2b", "BarlowCondensed-ExtraBold");
    c.strokeStyle("#3a2a20");
    c.lineWidth(3);
    c.beginPath();
    c.moveTo(380, 355);
    c.lineTo(570, 355);
    c.stroke();
    text(c, "SIGNATURE", 475, 390, 23, "#6e5141", "Arimo-Bold");
  });
}

Tex debtTex() {
  return tex(640, 440, [](Canvas& c) {
    c.fillStyle("#e9dcc0");
    c.fillRect(0, 0, 640, 440);
    c.strokeStyle("#7a4038");
    c.lineWidth(9);
    c.strokeRect(9, 9, 622, 422);
    c.fillStyle("#7a2c2c");
    c.fillRect(24, 24, 592, 74);
    text(c, "FINAL NOTICE", 320, 61, 54, "#f4e6c8", "ArchivoBlack-Regular");
    text(c, "OUTSTANDING DEBT", 320, 148, 38, "#4a2a22", "BarlowCondensed-ExtraBold");
    text(c, "50,000 EGP", 320, 232, 86, "#8a2020", "ArchivoBlack-Regular");
    c.strokeStyle("#6a4e3e");
    c.lineWidth(3);
    for (int i = 0; i < 2; i++) {
      c.beginPath();
      c.moveTo(70, 318 + i * 38);
      c.lineTo(570, 318 + i * 38);
      c.stroke();
    }
    text(c, "DUE TODAY", 320, 398, 36, "#4a2a22", "BarlowCondensed-ExtraBold");
  });
}

Tex paidTex() {
  return tex(640, 380, [](Canvas& c) {
    c.save();
    c.translate(320, 190);
    c.rotate(-0.14);
    c.globalAlpha(0.94);
    c.strokeStyle("#b31e28");
    c.lineWidth(14);
    c.beginPath();
    c.roundRect(-262, -128, 524, 256, 24);
    c.stroke();
    c.lineWidth(5);
    c.beginPath();
    c.roundRect(-238, -104, 476, 208, 14);
    c.stroke();
    text(c, "PAID", 0, -4, 166, "#b31e28", "ArchivoBlack-Regular");
    c.restore();
  });
}

Tex signatureTex() {
  return tex(520, 180, [](Canvas& c) {
    c.strokeStyle("#223254");
    c.lineWidth(8);
    c.lineCap("round");
    c.lineJoin("round");
    c.beginPath();
    c.moveTo(40, 112);
    c.bezierCurveTo(92, 22, 118, 40, 104, 118);
    c.bezierCurveTo(94, 158, 150, 52, 190, 88);
    c.bezierCurveTo(222, 118, 226, 60, 282, 74);
    c.bezierCurveTo(326, 86, 328, 142, 392, 92);
    c.bezierCurveTo(420, 68, 458, 80, 490, 60);
    c.stroke();
    c.lineWidth(4);
    c.beginPath();
    c.moveTo(64, 142);
    c.bezierCurveTo(178, 120, 316, 150, 476, 126);
    c.stroke();
  });
}

Tex priceTex() {
  return tex(512, 360, [](Canvas& c) {
    c.fillStyle("#e8d6a8");
    c.fillRect(0, 0, 512, 360);
    c.strokeStyle("#5b2a22");
    c.lineWidth(12);
    c.strokeRect(12, 12, 488, 336);
    c.fillStyle("#c4392f");
    c.fillRect(28, 28, 456, 66);
    text(c, "CASH FOR A DAY", 256, 61, 42, "#fff2d0", "BarlowCondensed-ExtraBold");
    text(c, "50,000", 256, 174, 118, "#2b1a18", "ArchivoBlack-Regular");
    text(c, "EGP", 256, 284, 78, "#a92228", "ArchivoBlack-Regular");
    c.beginPath();
    c.arc(256, 38, 11, 0, TAU);
    c.fillStyle("#171018");
    c.fill();
  });
}

Tex rainWindowTex() {
  return tex(640, 560, [](Canvas& c) {
    Gradient g = c.createLinearGradient(0, 0, 0, 560);
    g.addColorStop(0, "#172b5e").addColorStop(0.55, "#1c3e78").addColorStop(1, "#24325a");
    c.fillStyle(Paint(g));
    c.fillRect(0, 0, 640, 560);
    for (int i = 0; i < 10; i++) {
      double x = 20 + i * 68, h = 90 + 32 * ((i * 7) % 5), w = 46 + 8 * (i % 3);
      c.fillStyle("rgba(12,20,44,.8)");
      c.fillRect(x, 560 - h, w, h);
      for (int j = 0; j < 3; j++) {
        c.fillStyle((i + j) % 2 ? "rgba(255,196,104,.55)" : "rgba(116,210,232,.42)");
        c.fillRect(x + 9 + (j % 2) * 20, 560 - h + 18 + j * 28, 12, 16);
      }
    }
    c.fillStyle("rgba(255,170,80,.18)");
    c.beginPath();
    c.ellipse(230, 510, 190, 70, 0, 0, TAU);
    c.fill();
    c.strokeStyle("rgba(174,212,255,.55)");
    c.lineWidth(3);
    for (int i = 0; i < 38; i++) {
      double x = (i * 97 + 23) % 660 - 10, y = (i * 53) % 510;
      double len = 26 + (i % 5) * 12;
      c.beginPath();
      c.moveTo(x, y);
      c.lineTo(x - 26, y + len);
      c.stroke();
    }
    c.strokeStyle("rgba(220,238,255,.5)");
    c.lineWidth(4);
    for (int i = 0; i < 12; i++) {
      double x = 32 + i * 51, y = 70 + ((i * 13) % 140);
      c.beginPath();
      c.moveTo(x, y + 34);
      c.bezierCurveTo(x + 12, y + 8, x - 8, y, x + 2, y - 18);
      c.stroke();
    }
    c.strokeStyle("#321f2e");
    c.lineWidth(24);
    c.strokeRect(8, 8, 624, 544);
    c.lineWidth(14);
    c.beginPath();
    c.moveTo(320, 8);
    c.lineTo(320, 552);
    c.moveTo(8, 280);
    c.lineTo(632, 280);
    c.stroke();
  });
}

Tex puddleTex(int variant = 0) {
  return tex(512, 256, [variant](Canvas& c) {
    for (int i = 0; i < 4; i++) {
      double x = 90 + i * 108 + (variant % 2) * 26, y = 128 + ((i + variant) % 3 - 1) * 28;
      Gradient g = c.createRadialGradient(x, y, 4, x, y, 150);
      g.addColorStop(0, "rgba(210,232,255,.72)").addColorStop(0.28, "rgba(120,168,228,.40)").addColorStop(0.66, "rgba(42,76,142,.26)").addColorStop(1, "rgba(20,38,80,0)");
      c.fillStyle(Paint(g));
      c.beginPath();
      c.ellipse(x, y, 150, 64 + (i % 2) * 14, -0.08, 0, TAU);
      c.fill();
    }
    for (int i = 0; i < 6; i++) {
      double x = 40 + i * 84, w = 20 + (i % 3) * 12;
      c.fillStyle(i % 2 ? "rgba(255,186,92,.38)" : "rgba(100,215,238,.28)");
      c.fillRect(x, 90 + (i % 3) * 32, w, 110);
    }
  });
}

Tex photoTex() {
  return tex(300, 360, [](Canvas& c) {
    c.fillStyle("#f0dfc0");
    c.fillRect(0, 0, 300, 360);
    Gradient g = c.createLinearGradient(0, 0, 0, 360);
    g.addColorStop(0, "#71b3bd").addColorStop(1, "#d9a477");
    c.fillStyle(Paint(g));
    c.fillRect(22, 22, 256, 268);
    filled(c, [&] { c.arc(152, 146, 42, 0, TAU); }, "#8d5a44", "#25202a", 6);
    filled(c, [&] { c.ellipse(152, 238, 82, 82, 0, 0, TAU); }, "#c66e58", "#25202a", 6);
    filled(c, [&] { c.arc(154, 105, 42, PI * 0.9, PI * 2.08); }, "#2a1c22", "#25202a", 6);
    filled(c, [&] { c.arc(102, 230, 26, 0, TAU); }, "#6c4434", "#25202a", 5);
    c.fillStyle("#b18b52");
    c.fillRect(22, 290, 256, 4);
    text(c, "OUR GIRL", 150, 324, 32, "#38241d", "BarlowCondensed-ExtraBold");
  });
}

Tex zzzTex() {
  return tex(360, 260, [](Canvas& c) {
    text(c, "Z", 72, 184, 82, "#ffd37a", "ArchivoBlack-Regular");
    text(c, "z", 156, 104, 112, "#ffd37a", "ArchivoBlack-Regular");
    text(c, "Z", 254, 64, 82, "#ffd37a", "ArchivoBlack-Regular");
  });
}

Tex bubbleTex() {
  return tex(600, 460, [](Canvas& c) {
    filled(c, [&] {
      c.moveTo(90, 230);
      c.bezierCurveTo(52, 176, 74, 108, 138, 86);
      c.bezierCurveTo(160, 28, 234, 12, 284, 48);
      c.bezierCurveTo(338, 6, 430, 24, 452, 88);
      c.bezierCurveTo(528, 92, 566, 158, 532, 214);
      c.bezierCurveTo(556, 278, 500, 338, 428, 326);
      c.bezierCurveTo(392, 390, 308, 400, 268, 352);
      c.bezierCurveTo(208, 390, 132, 356, 126, 300);
      c.bezierCurveTo(84, 300, 66, 266, 90, 230);
    }, "rgba(22,22,44,.94)", "#f5bd65", 10);
    filled(c, [&] { c.arc(206, 394, 38, 0, TAU); }, "rgba(22,22,44,.94)", "#f5bd65", 8);
    filled(c, [&] { c.arc(150, 430, 22, 0, TAU); }, "rgba(22,22,44,.94)", "#f5bd65", 7);
    c.globalAlpha(0.32);
    filled(c, [&] { c.ellipse(302, 186, 62, 50, 0, 0, TAU); }, "#dfa164");
    filled(c, [&] { c.ellipse(302, 274, 94, 76, 0, 0, TAU); }, "#dfa164");
    c.globalAlpha(1);
    c.strokeStyle("rgba(255,216,142,.5)");
    c.lineWidth(7);
    c.setLineDash({16, 16});
    c.beginPath();
    c.ellipse(302, 224, 128, 108, -0.05, 0, TAU);
    c.stroke();
    c.setLineDash({});
    text(c, "?", 306, 204, 190, "#ffd27e", "ArchivoBlack-Regular");
  });
}

Tex rainOutsideTex() {
  return tex(640, 820, [](Canvas& c) {
    Gradient g = c.createLinearGradient(0, 0, 0, 820);
    g.addColorStop(0, "#0a1230").addColorStop(0.5, "#172958").addColorStop(1, "#1f3152");
    c.fillStyle(Paint(g));
    c.fillRect(0, 0, 640, 820);
    for (int i = 0; i < 7; i++) {
      double x = i * 96 - 20, w = 82 + (i % 3) * 16, top = 240 + (i * 73) % 200;
      c.fillStyle("rgba(8,12,30,.92)");
      c.fillRect(x, top, w, 820 - top);
      for (int j = 0; j < 9; j++) {
        int lit = (i * 5 + j * 3) % 7;
        if (lit < 4) {
          c.fillStyle(lit % 2 ? "rgba(255,190,96,.62)" : "rgba(126,202,255,.42)");
          c.fillRect(x + 16 + (j % 2) * 34, top + 44 + j * 48, 16, 24);
        }
      }
    }
    c.fillStyle("rgba(255,180,90,.15)");
    c.beginPath(); c.ellipse(160, 620, 170, 90, 0, 0, TAU); c.fill();
    c.fillStyle("rgba(110,196,255,.12)");
    c.beginPath(); c.ellipse(470, 650, 180, 80, 0, 0, TAU); c.fill();
    for (int i = 0; i < 9; i++) {
      double x = 40 + i * 68, y = 330 + (i * 59) % 240;
      c.fillStyle("rgba(240,196,116,.28)");
      c.fillRect(x, y, 12, 150);
    }
    c.strokeStyle("rgba(196,220,255,.50)");
    c.lineWidth(3);
    for (int i = 0; i < 110; i++) {
      double x = (i * 113 + 17) % 690 - 20, y = (i * 71) % 760, l = 26 + (i % 5) * 14;
      c.beginPath(); c.moveTo(x, y); c.lineTo(x - 15, y + l); c.stroke();
    }
    for (int i = 0; i < 8; i++) {
      double x = 60 + i * 76, y = 770 + (i % 2) * 20;
      c.fillStyle("rgba(170,214,255,.16)");
      c.beginPath(); c.ellipse(x, y, 72, 14, 0, 0, TAU); c.fill();
    }
  });
}

Tex dropsTex() {
  return tex(600, 820, [](Canvas& c) {
    for (int i = 0; i < 54; i++) {
      double x = (i * 173 + 31) % 590 + 6, y = (i * 97 + 13) % 760 + 10;
      double r = 4 + (i % 5) * 2.4, h = r * (1.2 + (i % 4) * 0.5);
      c.fillStyle("rgba(205,228,255,.34)");
      c.beginPath(); c.ellipse(x, y, r * 0.8, h, 0.05, 0, TAU); c.fill();
      c.fillStyle("rgba(255,255,255,.60)");
      c.beginPath(); c.ellipse(x - r * 0.22, y - h * 0.3, r * 0.22, h * 0.28, 0, 0, TAU); c.fill();
    }
    c.strokeStyle("rgba(206,230,255,.34)");
    c.lineWidth(3.4);
    c.lineCap("round");
    for (int i = 0; i < 18; i++) {
      double x = 24 + i * 33, y = (i * 67) % 260;
      c.beginPath();
      c.moveTo(x, y);
      c.bezierCurveTo(x + 8, y + 70, x - 10, y + 150, x + 4, y + 230 + (i % 3) * 60);
      c.stroke();
    }
  });
}

Tex handTex() {
  return tex(760, 460, [](Canvas& c) {
    const std::string skin = "#d9a273", skinHi = "#e9be92", ink = "#38221c", teal = "#2f7f88", tealDark = "#1c5058";
    const double INK = 11;
    auto rrect = [&](double x, double y, double w, double h, double r, const std::string& f, double lw) {
      filled(c, [&] { c.roundRect(x, y, w, h, r); }, f, ink, lw);
    };
    rrect(0, 150, 232, 172, 34, teal, 12);
    c.strokeStyle("rgba(13,49,55,.55)");
    c.lineWidth(5);
    for (int i = 0; i < 6; i++) {
      c.beginPath();
      c.moveTo(28, 178 + i * 24);
      c.quadraticCurveTo(108, 166 + i * 25, 200, 184 + i * 20);
      c.stroke();
    }
    // forearm and palm
    filled(c, [&] {
      c.moveTo(186, 186);
      c.bezierCurveTo(268, 176, 342, 166, 426, 158);
      c.bezierCurveTo(486, 136, 530, 126, 566, 148);
      c.bezierCurveTo(598, 166, 612, 208, 612, 238);
      c.bezierCurveTo(612, 276, 588, 312, 552, 322);
      c.bezierCurveTo(514, 332, 476, 322, 446, 306);
      c.bezierCurveTo(360, 320, 268, 324, 186, 318);
      c.closePath();
    }, skin, ink, INK);
    // cuff
    rrect(164, 154, 60, 176, 18, tealDark, 11);
    c.strokeStyle("rgba(156,224,224,.28)");
    c.lineWidth(4);
    for (int i = 0; i < 5; i++) { c.beginPath(); c.moveTo(178 + i * 9, 168); c.lineTo(180 + i * 9, 316); c.stroke(); }
    // fingers
    auto finger = [&](double x, double y, double w, double h, double rot) {
      filled(c, [&] { c.save(); c.translate(x, y); c.rotate(rot); c.roundRect(-w * 0.5, -h * 0.5, w, h, h * 0.48); c.restore(); }, skin, ink, INK);
      c.save(); c.translate(x, y); c.rotate(rot); c.fillStyle(skinHi); c.beginPath(); c.roundRect(-w * 0.26, -h * 0.30, w * 0.76, h * 0.22, h * 0.12); c.fill(); c.restore();
    };
    finger(556, 162, 188, 42, -0.17);
    finger(574, 206, 212, 44, -0.08);
    finger(574, 254, 204, 45, 0.02);
    finger(558, 300, 170, 42, 0.14);
    // thumb
    filled(c, [&] { c.save(); c.translate(494, 322); c.rotate(-0.42); c.roundRect(-92, -28, 184, 56, 27); c.restore(); }, skin, ink, INK);
    c.beginPath(); c.moveTo(446, 248); c.bezierCurveTo(466, 268, 496, 282, 526, 286); c.strokeStyle("rgba(94,54,36,.55)"); c.lineWidth(5); c.stroke();
    // bare wrist: pale mark where the bangle used to sit
    c.save();
    c.globalAlpha(0.82);
    filled(c, [&] { c.ellipse(388, 240, 24, 70, -0.13, 0, TAU); }, "rgba(255,224,172,.30)");
    c.restore();
    c.strokeStyle("rgba(255,214,128,.72)");
    c.lineWidth(5.5);
    c.setLineDash({12, 10});
    c.beginPath(); c.ellipse(388, 240, 30, 76, -0.13, 0, TAU); c.stroke();
    c.setLineDash({});
    auto spark = [&](double x, double y, double s) {
      c.strokeStyle("rgba(255,230,156,.88)");
      c.lineWidth(4);
      c.beginPath(); c.moveTo(x - s, y); c.lineTo(x + s, y); c.moveTo(x, y - s); c.lineTo(x, y + s); c.stroke();
    };
    spark(340, 180, 14); spark(436, 308, 11); spark(354, 312, 9);
    // tiny dots of the missing gold
    c.fillStyle("rgba(255,221,142,.8)");
    for (int i = 0; i < 5; i++) { c.beginPath(); c.arc(378 + i * 8, 262 - i * 19, 4, 0, TAU); c.fill(); }
  });
}

Tex babyTex() {
  return tex(380, 480, [](Canvas& c) {
    const std::string ink = "#352a32", skin = "#e8b889", blanket = "#a9cbdc", blanket2 = "#d9edf1";
    // swaddle
    filled(c, [&] { c.ellipse(190, 330, 128, 122, 0, 0, TAU); }, blanket, ink, 12);
    filled(c, [&] {
      c.moveTo(84, 302);
      c.bezierCurveTo(130, 256, 248, 250, 298, 300);
      c.bezierCurveTo(274, 350, 206, 370, 140, 356);
      c.bezierCurveTo(110, 348, 86, 326, 84, 302);
      c.closePath();
    }, blanket2, ink, 9);
    c.strokeStyle("rgba(58,88,108,.5)");
    c.lineWidth(5);
    for (int i = 0; i < 3; i++) {
      c.beginPath();
      c.moveTo(112 + i * 14, 314 + i * 20);
      c.bezierCurveTo(158, 282 + i * 18, 230, 280 + i * 18, 274 - i * 13, 316 + i * 18);
      c.stroke();
    }
    // little heart
    filled(c, [&] {
      c.moveTo(234, 382);
      c.bezierCurveTo(226, 360, 250, 350, 256, 370);
      c.bezierCurveTo(264, 348, 288, 360, 278, 382);
      c.bezierCurveTo(270, 400, 256, 408, 256, 408);
      c.bezierCurveTo(256, 408, 242, 400, 234, 382);
      c.closePath();
    }, "#e98088", ink, 6);
    // head
    filled(c, [&] { c.arc(190, 168, 82, 0, TAU); }, skin, ink, 12);
    // hair tuft
    filled(c, [&] {
      c.moveTo(154, 98);
      c.bezierCurveTo(168, 62, 204, 56, 220, 82);
      c.bezierCurveTo(204, 76, 190, 86, 190, 104);
      c.closePath();
    }, "#3b2c2d", ink, 7);
    // ears
    filled(c, [&] { c.ellipse(112, 174, 16, 22, -0.12, 0, TAU); }, skin, ink, 8);
    filled(c, [&] { c.ellipse(268, 174, 16, 22, 0.12, 0, TAU); }, skin, ink, 8);
    // closed eyes
    c.strokeStyle(ink); c.lineWidth(8); c.lineCap("round");
    c.beginPath(); c.arc(160, 164, 17, 0.18, PI - 0.18); c.stroke();
    c.beginPath(); c.arc(222, 164, 17, 0.18, PI - 0.18); c.stroke();
    // cheeks, nose, mouth
    c.fillStyle("rgba(236,130,116,.45)");
    c.beginPath(); c.ellipse(132, 202, 22, 14, 0, 0, TAU); c.fill();
    c.beginPath(); c.ellipse(248, 202, 22, 14, 0, 0, TAU); c.fill();
    c.strokeStyle("rgba(120,72,52,.75)"); c.lineWidth(5);
    c.beginPath(); c.arc(192, 188, 10, 0.1, PI - 0.6); c.stroke();
    c.fillStyle("#9c4548");
    c.beginPath(); c.ellipse(192, 216, 11, 7, 0, 0, TAU); c.fill();
    // tiny hands peeking
    filled(c, [&] { c.ellipse(118, 270, 30, 22, -0.5, 0, TAU); }, skin, ink, 9);
    filled(c, [&] { c.ellipse(268, 270, 30, 22, 0.5, 0, TAU); }, skin, ink, 9);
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

N babyProp() {
  static Mat m = surf("#ffffff", {.pattern = Pat::None, .rough = .84, .map = babyTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -2, .key = "babycard"});
  N g = group();
  N n = mesh(planeGeo(.46, .58), m);
  n->order = 6; n->cast = false;
  g->add(n);
  return g;
}

N handProp(double w = .72, double h = .44) {
  static Mat m = surf("#ffffff", {.pattern = Pat::None, .rough = .8, .emit = .10, .map = handTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "handcard"});
  N n = mesh(planeGeo(w, h), m);
  n->order = 7; n->cast = false;
  return n;
}

std::shared_ptr<Actor> addActor(World& w, const char* name, vec3 at, double base = 0, double turn = .35, double h = 1, bool seated = false) {
  auto a = w.keep(std::make_shared<Actor>(name, ActorOpt{.at = at, .base = base, .turn = turn, .h = h, .seated = seated}));
  w.add(a->node);
  return a;
}

void camMove(World& w, double dur, vec3 p0, vec3 l0, vec3 p1, vec3 l1, double f0 = 46, double f1 = 46, const std::string& ease = "inOut") {
  w.camera = cameraPath({{.t = 0, .p = p0, .look = l0, .fov = f0, .move = 0}, {.t = dur, .p = p1, .look = l1, .fov = f1, .move = dur, .ease = ease}});
}

void addCash(World& w, vec3 c, double s = 1) {
  Mat note = surf("#d8b85c", {.pattern = Pat::None, .rough = .76, .key = "noteA"});
  Mat note2 = surf("#82a85e", {.pattern = Pat::None, .rough = .76, .key = "noteB"});
  Mat band = surf("#f2e6c0", {.pattern = Pat::None, .rough = .82, .key = "noteBand"});
  N g = group();
  for (int k = 0; k < 4; k++) {
    double x = c.x + (k - 1.5) * .23 * s, z = c.z + ((k % 2) ? .06 : -.055) * s;
    for (int i = 0; i < 5; i++) g->add(box({.25 * s, .022 * s, .155 * s}, {x + i * .008 * s, c.y + (i + .5) * .022 * s, z}, i % 2 ? note : note2, {.r = .004 * s}));
    g->add(box({.055 * s, .135 * s, .17 * s}, {x + .02 * s, c.y + .072 * s, z}, band, {.r = .008 * s}));
  }
  g->add(box({.27 * s, .016 * s, .17 * s}, {c.x - .02 * s, c.y + .012 * s, c.z + .16 * s}, note, {.r = .004 * s}));
  g->add(box({.25 * s, .016 * s, .16 * s}, {c.x + .18 * s, c.y + .014 * s, c.z - .15 * s}, note2, {.r = .004 * s}));
  w.add(g);
}

void addPriceTag(World& w, vec3 p, double s = 1) {
  w.add(decal(priceTex(), .58 * s, .41 * s, p, {.rough = .75, .emit = .14}));
}

void addContract(World& w, vec3 c, double s = 1, bool withSign = false) {
  N d = decal(contractTex(), .68 * s, .48 * s, c + vec3(0, .006, 0), {.rot = {-PI / 2, 0, 0}, .rough = .86, .emit = .06});
  d->rot = quat::axis({1, 0, 0}, -PI / 2) * quat::axis({0, 0, 1}, -0.07);
  w.add(d);
  if (withSign) {
    N sig = decal(signatureTex(), .34 * s, .13 * s, c + vec3(.07 * s, .012, -.005 * s), {.rough = .86, .emit = .10});
    sig->rot = quat::axis({1, 0, 0}, -PI / 2) * quat::axis({0, 0, 1}, -0.10);
    w.add(sig);
  }
}

void addGold(World& w, vec3 c, double s = 1) {
  Mat gold = surf("#efc14d", {.pattern = Pat::None, .rough = .22, .metal = .88, .emit = .10, .emitCol = "#ffd36a", .env = .28, .key = "gold"});
  Mat velvet = surf("#3d1830", {.pattern = Pat::None, .rough = .88, .key = "velvetTray"});
  N g = group();
  g->add(box({.72 * s, .045 * s, .44 * s}, {c.x, c.y + .022 * s, c.z}, velvet, {.r = .025 * s}));
  g->add(box({.66 * s, .02 * s, .38 * s}, {c.x, c.y + .052 * s, c.z}, surf("#6c2e4c", {.pattern = Pat::None, .rough = .8, .key = "velvetIn"}), {.r = .015 * s}));
  double y = c.y + .075 * s;
  for (int i = 0; i < 8; i++) {
    double x = c.x - .25 * s + (i % 4) * .155 * s, z = c.z + (i < 4 ? -.09 : .07) * s;
    double R = (.068 + (i % 3) * .012) * s;
    g->add(mesh(torusGeo(R, .017 * s, 8, 20), gold, {x + (i % 2) * .02, y + (i % 3) * .025 * s, z}, quat::axis({1, 0, 0}, PI / 2) * quat::axis({0, 1, 0}, i * .7)));
  }
  for (int i = 0; i < 5; i++) g->add(mesh(torusGeo((.07 + i * .013) * s, .012 * s, 8, 20), gold, {c.x + .04 * s + i * .012 * s, y + .07 * s + i * .017 * s, c.z + .01 * s}, quat::axis({1, 0, 0}, PI / 2 + .12 * i) * quat::axis({0, 1, 0}, i * .5)));
  w.add(g);
}

void buildShopSet(World& w) {
  Mat wallMat = surf("#1e2938", {.pattern = Pat::Paint, .w = 1.2, .h = .6, .rough = .84, .key = "shopwall"});
  Mat wood = surf("#4b2b25", {.pattern = Pat::Planks, .w = 1.4, .h = .18, .rough = .62, .key = "shopwood"});
  Mat floorMat = surf("#55342c", {.pattern = Pat::Planks, .w = 1.5, .h = .16, .rough = .44, .ink = .55, .key = "shopfloor"});
  Mat shelfMat = surf("#39221f", {.pattern = Pat::None, .rough = .58, .key = "shelf"});
  Mat counterMat = surf("#4a2029", {.pattern = Pat::Block, .w = .8, .h = .4, .rough = .56, .ink = .42, .key = "counter"});
  Mat topMat = surf("#2a1a20", {.pattern = Pat::None, .rough = .28, .metal = .15, .env = .14, .key = "countertop"});
  Mat goldTrim = surf("#b9893d", {.pattern = Pat::None, .rough = .35, .metal = .45, .key = "trim"});
  Mat dark = surf("#17131b", {.pattern = Pat::None, .rough = .7, .key = "shopdark"});
  Mat jar = surf("#1b4952", {.pattern = Pat::None, .rough = .26, .env = .3, .key = "memoryjar"});
  N s = group();
  s->add(box({9.2, .18, 8.6}, {0, -.09, -.35}, floorMat));
  s->add(box({9.4, 4.4, .22}, {0, 2.2, -4.0}, wallMat));
  s->add(box({.22, 4.4, 8.0}, {-4.6, 2.2, .0}, wallMat));
  s->add(box({.22, 4.4, 8.0}, {4.6, 2.2, .0}, wallMat));
  s->add(box({9.4, .16, 8.4}, {0, 4.35, -.2}, surf("#7a6a5e", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .9, .emit = .05, .key = "shopceiling"})));
  for (double x : {-3.1, -1.05, 1.05, 3.1}) s->add(box({.18, .22, 8.2}, {x, 4.16, -.2}, shelfMat, {.r = .02}));
  s->add(box({9.0, .30, .12}, {0, .15, -3.82}, wood));
  // shelves of sold days
  const double rows[] = {1.25, 1.98, 2.71};
  for (double ry : rows) s->add(box({8.1, .075, .4}, {0, ry - .038, -3.72}, shelfMat, {.r = .012}));
  for (double x : {-4.0, -2.45, -.9, .65, 2.2, 3.75}) s->add(box({.075, 2.95, .36}, {x, 2.05, -3.76}, shelfMat));
  s->add(box({8.2, .07, .42}, {0, 3.06, -3.71}, shelfMat));
  std::vector<Mat> glows;
  for (const char* q : {"#42d7d0", "#ffb34b", "#cb73ff", "#ff6e8f", "#ffe28a"}) glows.push_back(glowMat(q, 1.05));
  for (int i = 0; i < 3; i++) for (int j = 0; j < 13; j++) {
    int pat = (i * 5 + j * 7) % 6;
    if (pat == 4) continue;
    double x = -3.72 + j * .61 + (i % 2) * .06, y = rows[i], z = -3.56;
    Mat gm = glows[(i * 3 + j * 2) % (int)glows.size()];
    if (pat == 0 || pat == 3) {
      s->add(mesh(sphereGeo(.105 + (j % 3) * .018, 14, 10), gm, {x, y + .13, z}));
      s->add(mesh(torusGeo(.07, .017, 7, 16), shelfMat, {x, y + .024, z}, quat::axis({1, 0, 0}, PI / 2)));
    } else {
      s->add(mesh(cylinderGeo(.075, .092, .24, 10), jar, {x, y + .122, z}));
      s->add(mesh(sphereGeo(.057, 10, 8), gm, {x, y + .252, z}));
      s->add(mesh(cylinderGeo(.083, .083, .028, 10), shelfMat, {x, y + .244, z}));
    }
  }
  N sign = mesh(planeGeo(4.1, 1.15), surf("#ffffff", {.pattern = Pat::None, .rough = .78, .emit = .52, .map = signTex("MEMORIES", "WE BUY DAYS"), .key = "shopsign"}), {0, 3.62, -3.865});
  sign->cast = false; s->add(sign);
  // counter
  s->add(box({4.5, 1.04, .68}, {0, .52, -1.47}, counterMat, {.r = .035}));
  s->add(box({4.66, .09, .84}, {0, 1.09, -1.47}, topMat, {.r = .028}));
  s->add(box({4.22, .075, .08}, {0, .91, -1.105}, goldTrim, {.r = .012}));
  s->add(box({4.22, .065, .08}, {0, .20, -1.105}, goldTrim, {.r = .012}));
  for (int i = 0; i < 3; i++) {
    double x = -1.45 + i * 1.45;
    s->add(box({1.18, .45, .045}, {x, .58, -1.11}, dark, {.r = .025}));
    s->add(box({1.02, .31, .052}, {x, .58, -1.095}, counterMat, {.r = .02}));
  }
  // hanging lamps
  for (double x : {-2.15, 0.0, 2.15}) {
    double z = -1.3;
    s->add(box({.025, .78, .025}, {x, 3.87, z}, dark));
    s->add(mesh(coneGeo(.22, .27, 18, true), dark, {x, 3.38, z}));
    s->add(mesh(sphereGeo(.105, 14, 10), glowMat("#ffbe68", 1.5), {x, 3.23, z}));
  }
  // side props
  s->add(box({.75, .95, .75}, {-3.95, .475, -2.05}, shelfMat, {.r = .04}));
  s->add(mesh(cylinderGeo(.18, .22, .36, 12), jar, {-3.95, 1.13, -2.05}));
  s->add(mesh(sphereGeo(.12, 14, 10), glows[3], {-3.95, 1.37, -2.05}));
  s->add(box({.42, .62, .36}, {3.95, .31, -2.15}, wood, {.r = .04}));
  s->add(mesh(cylinderGeo(.12, .15, .28, 12), jar, {3.95, .78, -2.15}));
  s->add(mesh(sphereGeo(.09, 14, 10), glows[1], {3.95, .97, -2.15}));
  w.add(bake(s));
}

W shopWorld() {
  auto w = std::make_shared<World>("roomNight");
  breathe(*w, {.place = "room"});
  Look& L = w->look; L.expo = 1.08; L.bloom = .36; L.bloomAt = 2.1; L.vig = .12; L.sat = 1.08;
  buildShopSet(*w);
  w->lamps = {
    {{-1.9, 3.0, -.9}, hex("#ffb25e"), 2.0, 9},
    {{1.9, 3.0, -.9}, hex("#ffc27a"), 1.8, 9},
    {{0, 2.15, -2.5}, hex("#ff9c5a"), 1.0, 6},
    {{-2.7, 2.2, -3.3}, hex("#48d6cf"), 1.0, 6},
    {{2.7, 2.2, -3.3}, hex("#c06bff"), .8, 6},
  };
  w->nearShadow = {{0.2, 0.6, -1.2}, 12};
  return w;
}

// ---------------------------------------------------------------- timing helpers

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

Tex nightWindowTex() {
  return tex(640, 560, [](Canvas& c) {
    Gradient g = c.createLinearGradient(0, 0, 0, 560);
    g.addColorStop(0, "#0d1a40").addColorStop(0.55, "#152858").addColorStop(1, "#1c2c50");
    c.fillStyle(Paint(g));
    c.fillRect(0, 0, 640, 560);
    c.fillStyle("rgba(244,240,214,.13)");
    c.beginPath(); c.arc(498, 108, 74, 0, TAU); c.fill();
    c.fillStyle("rgba(246,242,216,.95)");
    c.beginPath(); c.arc(498, 108, 44, 0, TAU); c.fill();
    c.fillStyle("rgba(13,26,64,.92)");
    c.beginPath(); c.arc(520, 94, 38, 0, TAU); c.fill();
    for (int i = 0; i < 30; i++) {
      double x = (i * 149 + 53) % 620 + 10, y = (i * 89 + 31) % 330 + 8;
      c.fillStyle(i % 3 ? "rgba(214,226,255,.65)" : "rgba(255,238,190,.75)");
      c.beginPath(); c.arc(x, y, 1.6 + (i % 3), 0, TAU); c.fill();
    }
    for (int i = 0; i < 9; i++) {
      double x = i * 76 - 14, w = 58 + (i % 3) * 14, h = 120 + ((i * 53) % 130);
      c.fillStyle("rgba(9,15,36,.9)");
      c.fillRect(x, 560 - h, w, h);
      for (int j = 0; j < 4; j++) {
        int lit = (i * 3 + j * 5) % 6;
        if (lit < 3) {
          c.fillStyle(lit % 2 ? "rgba(255,196,104,.5)" : "rgba(126,202,255,.35)");
          c.fillRect(x + 10 + (j % 2) * 26, 560 - h + 16 + j * 30, 12, 16);
        }
      }
    }
    c.strokeStyle("#321f2e");
    c.lineWidth(24);
    c.strokeRect(8, 8, 624, 544);
    c.lineWidth(14);
    c.beginPath();
    c.moveTo(320, 8);
    c.lineTo(320, 552);
    c.moveTo(8, 280);
    c.lineTo(632, 280);
    c.stroke();
  });
}

W rainWorld() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f0d8bc";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  return w;
}

void addPuddle(World& w, vec3 c, double s, int n) {
  for (int i = 0; i < n; i++)
    w.add(decal(puddleTex(i), 1.7 * s, 0.85 * s, {c.x + (i - 1) * 1.45 * s, c.y, c.z + ((i % 2) ? 0.5 : -0.42) * s}, {.rot = {-PI / 2, 0, 0.4 * i}, .rough = 0.18, .emit = 0.05}));
}

struct ShopCast { W w; std::shared_ptr<Actor> kamal, merchant; };

ShopCast shopCast() {
  ShopCast s;
  s.w = shopWorld();
  s.kamal = addActor(*s.w, "kamal", {0.55, 0, -0.35}, PI - 0.3, 0.4);
  s.merchant = addActor(*s.w, "merchant", {-0.55, 0, -2.35}, 0.3, 0.35);
  s.kamal->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{-0.45, 0.05}});
  s.merchant->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed"});
  return s;
}

N shopDoor(World& w, bool open) {
  Mat wood = surf("#3a2420", {.pattern = Pat::Planks, .w = 1.0, .h = .22, .rough = .6});
  Mat dark = surf("#141018", {.pattern = Pat::None, .rough = .7});
  Mat brass = surf("#b9893d", {.pattern = Pat::None, .rough = .35, .metal = .5});
  N g = group();
  g->pos = {-0.55, 0, 0.22};
  N panel = group();
  panel->add(box({1.06, 2.16, .07}, {0.53, 1.08, 0}, wood, {.r = .02}));
  panel->add(box({.62, .42, .03}, {0.53, 1.62, .04}, dark, {.r = .02}));
  panel->add(mesh(sphereGeo(.045, 10, 8), brass, {0.95, 1.02, .06}));
  panel->rot = quat::axis({0, 1, 0}, open ? 1.15 : 0);
  g->add(panel);
  w.add(g);
  return g;
}

// ---------------------------------------------------------------- the home: living room

void buildLivingSet(World& w, bool rainy) {
  Mat wallM = surf("#54404e", {.pattern = Pat::Paint, .w = 1.3, .h = .62, .rough = .9});
  Mat floorM = surf("#6e4630", {.pattern = Pat::Planks, .w = 1.7, .h = .17, .rough = .5, .ink = .5});
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  Mat sofaM = surf("#7a3038", {.pattern = Pat::None, .rough = .85});
  Mat sofa2 = surf("#94443c", {.pattern = Pat::None, .rough = .88});
  Mat rugM = surf("#8a5a3a", {.pattern = Pat::Speckle, .w = .5, .h = .5, .rough = .95});
  Mat dark = surf("#221a24", {.pattern = Pat::None, .rough = .7});
  Mat white = surf("#e8dcc8", {.pattern = Pat::None, .rough = .8});
  Mat jar = surf("#1b4952", {.pattern = Pat::None, .rough = .3});
  N s = group();
  s->add(box({9.5, .2, 8.4}, {0, -.1, -.6}, floorM));
  s->add(wall(-4.75, 4.75, 0, 4.2, -3.7, {{1.9, 1.25, 3.5, 2.85}}, .22, wallM));
  s->add(box({.22, 4.2, 8.0}, {-4.75, 2.1, -.6}, wallM));
  s->add(box({9.9, .16, 8.6}, {0, 4.28, -.5}, surf("#6e5a64", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .9, .emit = .05, .key = "livceiling"})));
  for (double z : {-2.6, -0.6, 1.4}) s->add(box({9.5, .2, .16}, {0, 4.1, z}, wood, {.r = .02}));
  N win = mesh(planeGeo(1.6, 1.6), surf("#ffffff", {.pattern = Pat::None, .rough = .3, .emit = rainy ? .3 : .12, .map = rainy ? rainWindowTex() : nightWindowTex(), .key = rainy ? "livwinR" : "livwinN"}), {2.7, 2.05, -3.68});
  win->cast = false;
  s->add(win);
  for (double x : {1.9, 2.7, 3.5}) s->add(box({.07, 1.66, .09}, {x, 2.05, -3.64}, white));
  for (double y : {1.25, 2.05, 2.85}) s->add(box({1.66, .07, .09}, {2.7, y, -3.64}, white));
  s->add(box({.22, 4.2, 4.1}, {4.75, 2.1, -1.65}, wallM));
  s->add(box({.22, 4.2, 2.2}, {4.75, 2.1, 2.7}, wallM));
  s->add(box({.22, 2.0, 1.2}, {4.75, 3.2, 1.0}, wallM));
  s->add(box({.1, 2.2, .12}, {4.62, 1.1, 0.4}, wood));
  s->add(box({.1, 2.2, .12}, {4.62, 1.1, 1.6}, wood));
  s->add(box({.1, .12, 1.32}, {4.62, 2.2, 1.0}, wood));
  s->add(box({.06, 2.2, 1.2}, {4.86, 1.1, 1.0}, dark));
  s->add(box({3.0, .42, .95}, {-1.3, .21, -2.7}, sofaM, {.r = .08}));
  s->add(box({3.0, .8, .25}, {-1.3, .78, -3.1}, sofaM, {.r = .09}));
  s->add(box({.28, .78, .95}, {-2.66, .52, -2.7}, sofaM, {.r = .1}));
  s->add(box({.28, .78, .95}, {0.06, .52, -2.7}, sofaM, {.r = .1}));
  for (double x : {-1.95, -1.3, -0.65}) s->add(box({.62, .16, .66}, {x, .5, -2.56}, sofa2, {.r = .07}));
  for (double x : {-1.95, -1.3, -0.65}) s->add(box({.58, .5, .16}, {x, .86, -3.0}, sofa2, {.r = .07, .rot = {-0.16, 0, 0}}));
  s->add(box({3.6, .024, 2.3}, {0.3, .012, 0.1}, rugM, {.r = .01}));
  s->add(box({.55, .06, .5}, {1.15, .62, -3.0}, wood, {.r = .02}));
  for (double dx : {-0.22, 0.22}) for (double dz : {-0.19, 0.19}) s->add(box({.05, .6, .05}, {1.15 + dx, .3, -3.0 + dz}, wood));
  s->add(mesh(cylinderGeo(.03, .04, .34, 10), dark, {1.15, .82, -3.0}));
  s->add(mesh(coneGeo(.16, .2, 16, true), surf("#ffd68a", {.pattern = Pat::None, .rough = .6, .emit = .8, .side = Side::Double}), {1.15, 1.06, -3.0}));
  s->add(mesh(sphereGeo(.07, 12, 8), glowMat("#ffca7a", 1.6), {1.15, 1.0, -3.0}));
  s->add(decal(photoTex(), .52, .62, {-1.3, 2.35, -3.66}, {.rough = .85, .emit = .05}));
  s->add(box({.34, .06, 1.1}, {-4.5, 1.7, -1.6}, wood, {.r = .02}));
  s->add(mesh(cylinderGeo(.09, .11, .26, 12), jar, {-4.5, 1.86, -1.9}));
  s->add(mesh(sphereGeo(.06, 10, 8), glowMat("#42d7d0", 1.1), {-4.5, 2.02, -1.9}));
  s->add(mesh(cylinderGeo(.08, .1, .22, 12), jar, {-4.5, 1.84, -1.25}));
  s->add(mesh(sphereGeo(.055, 10, 8), glowMat("#ffb34b", 1.1), {-4.5, 1.98, -1.25}));
  s->add(mesh(cylinderGeo(.16, .2, .3, 12), surf("#8a4a32", {.pattern = Pat::None, .rough = .8}), {-3.9, .15, -3.0}));
  s->add(mesh(icoGeo(.34, 1), surf("#4a7a3a", {.pattern = Pat::None, .rough = .9}), {-3.9, .62, -3.0}));
  w.add(bake(s));
}

W livingWorld(bool rainy) {
  auto w = std::make_shared<World>("roomNight");
  Look& L = w->look;
  L.expo = 1.05; L.bloom = .34; L.bloomAt = 1.9; L.vig = .14; L.sat = 1.05; L.interior = true;
  breathe(*w, {.place = "room"});
  buildLivingSet(*w, rainy);
  w->lamps = {
    {{-1.2, 2.3, -2.3}, hex("#ffb45e"), 2.0, 8},
    {{1.15, 1.15, -2.85}, hex("#ffc27a"), 1.3, 5},
    {{2.7, 2.0, -3.3}, rainy ? hex("#6a8ad8") : hex("#5a78c8"), .55, 6},
    {{-3.9, 1.0, -2.6}, hex("#c06bff"), .35, 4},
  };
  w->nearShadow = {{0, 0.6, -0.8}, 12};
  return w;
}

// ---------------------------------------------------------------- the home: bedroom

void buildBedSet(World& w) {
  Mat wallM = surf("#4e3c50", {.pattern = Pat::Paint, .w = 1.3, .h = .62, .rough = .9});
  Mat floorM = surf("#66412c", {.pattern = Pat::Planks, .w = 1.7, .h = .17, .rough = .5, .ink = .5});
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .6});
  Mat sheet = surf("#d8cdb8", {.pattern = Pat::None, .rough = .9});
  Mat blanket = surf("#8a4038", {.pattern = Pat::None, .rough = .92});
  Mat white = surf("#e8dcc8", {.pattern = Pat::None, .rough = .8});
  Mat dark = surf("#221a24", {.pattern = Pat::None, .rough = .7});
  N s = group();
  s->add(box({8.5, .2, 7.5}, {0, -.1, -.8}, floorM));
  s->add(wall(-4.25, 4.25, 0, 4.0, -3.2, {{-3.3, 1.3, -1.7, 2.9}}, .22, wallM));
  s->add(box({.22, 4.0, 7.0}, {4.25, 2.1, -.8}, wallM));
  s->add(box({8.9, .16, 7.6}, {0, 4.08, -.8}, surf("#665468", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .9, .emit = .05, .key = "bedceiling"})));
  for (double z : {-2.4, -0.4}) s->add(box({8.5, .18, .15}, {0, 3.92, z}, wood, {.r = .02}));
  N win = mesh(planeGeo(1.6, 1.6), surf("#ffffff", {.pattern = Pat::None, .rough = .3, .emit = .12, .map = nightWindowTex(), .key = "bedwin"}), {-2.5, 2.1, -3.12});
  win->cast = false;
  s->add(win);
  for (double x : {-3.3, -2.5, -1.7}) s->add(box({.07, 1.66, .09}, {x, 2.1, -3.08}, white));
  for (double y : {1.3, 2.1, 2.9}) s->add(box({1.66, .07, .09}, {-2.5, y, -3.08}, white));
  s->add(box({1.6, .32, 2.2}, {0.3, .16, -1.7}, wood, {.r = .03}));
  s->add(box({1.5, .2, 2.1}, {0.3, .42, -1.7}, sheet, {.r = .05}));
  s->add(box({1.56, .12, 1.35}, {0.3, .56, -1.28}, blanket, {.r = .05}));
  s->add(box({.75, .16, .42}, {0.3, .6, -2.45}, white, {.r = .07}));
  s->add(box({1.6, .85, .12}, {0.3, .75, -2.85}, wood, {.r = .03}));
  s->add(box({.5, .06, .45}, {1.55, .6, -2.5}, wood, {.r = .02}));
  for (double dx : {-0.2, 0.2}) for (double dz : {-0.17, 0.17}) s->add(box({.05, .58, .05}, {1.55 + dx, .29, -2.5 + dz}, wood));
  s->add(mesh(cylinderGeo(.028, .038, .3, 10), dark, {1.55, .78, -2.5}));
  s->add(mesh(coneGeo(.15, .19, 16, true), surf("#ffd68a", {.pattern = Pat::None, .rough = .6, .emit = .8, .side = Side::Double}), {1.55, 1.0, -2.5}));
  s->add(mesh(sphereGeo(.065, 12, 8), glowMat("#ffca7a", 1.6), {1.55, .95, -2.5}));
  s->add(decal(photoTex(), .48, .58, {0.3, 2.3, -3.06}, {.rough = .85, .emit = .05}));
  s->add(box({2.6, .024, 1.7}, {0.2, .012, 0.3}, surf("#7a4a3a", {.pattern = Pat::Speckle, .w = .5, .h = .5, .rough = .95}), {.r = .01}));
  w.add(bake(s));
}

W bedroomWorld() {
  auto w = std::make_shared<World>("roomNight");
  Look& L = w->look;
  L.expo = 1.02; L.bloom = .3; L.bloomAt = 2.0; L.vig = .16; L.sat = 1.02; L.interior = true;
  breathe(*w, {.place = "room"});
  buildBedSet(*w);
  w->lamps = {
    {{1.55, 1.05, -2.4}, hex("#ffb45e"), 1.7, 6},
    {{-2.5, 2.0, -2.9}, hex("#5a78c8"), .5, 6},
    {{0.3, 1.6, -1.6}, hex("#ffc27a"), .5, 5},
  };
  w->nearShadow = {{0.3, 0.6, -1.6}, 10};
  return w;
}

// ---------------------------------------------------------------- the street: shop front, home front

void buildShopFront(World& w) {
  Mat wallM = surf("#252e42", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .88});
  Mat wood = surf("#3a2420", {.pattern = Pat::Planks, .w = 1.2, .h = .2, .rough = .62});
  Mat dark = surf("#141018", {.pattern = Pat::None, .rough = .7});
  Mat stone = surf("#4a4456", {.pattern = Pat::Block, .w = .9, .h = .45, .rough = .8});
  Mat pave = surf("#333a4e", {.pattern = Pat::Paving, .w = 1.1, .h = .8, .rough = .35, .ink = .3});
  N s = group();
  s->add(box({15, .3, 9}, {0, -.15, 4.0}, pave));
  s->add(box({9.0, 4.8, .4}, {0, 2.4, 0}, wallM));
  s->add(box({9.4, .3, .55}, {0, 4.65, 0.1}, stone));
  s->add(box({1.3, 2.4, .12}, {0, 1.2, 0.16}, dark));
  for (double x : {-0.72, 0.72}) s->add(box({.14, 2.5, .18}, {x, 1.25, 0.24}, wood, {.r = .02}));
  s->add(box({1.58, .16, .18}, {0, 2.52, 0.24}, wood, {.r = .02}));
  s->add(box({1.8, 1.55, .1}, {2.35, 1.8, 0.17}, dark));
  N glow = mesh(planeGeo(1.62, 1.38), surf("#ffbe68", {.pattern = Pat::None, .rough = .4, .emit = .85, .emitCol = "#ffab4a", .key = "sfwin"}), {2.35, 1.8, 0.23});
  glow->cast = false;
  s->add(glow);
  s->add(box({.06, 1.4, .06}, {2.35, 1.8, 0.27}, wood));
  s->add(box({1.64, .06, .06}, {2.35, 1.8, 0.27}, wood));
  N sign = mesh(planeGeo(3.5, .98), surf("#ffffff", {.pattern = Pat::None, .rough = .7, .emit = .5, .map = signTex("MEMORIES", "WE BUY DAYS"), .key = "sfsign"}), {0, 3.45, 0.28});
  sign->cast = false;
  s->add(sign);
  s->add(box({.05, .5, .05}, {0, 2.95, 0.3}, dark));
  s->add(mesh(coneGeo(.17, .2, 14, true), dark, {0, 2.68, 0.36}));
  s->add(mesh(sphereGeo(.085, 12, 8), glowMat("#ffbe68", 1.6), {0, 2.56, 0.36}));
  s->add(box({1.9, .14, .6}, {0, .07, 0.55}, stone, {.r = .02}));
  s->add(box({5.5, 4.4, .35}, {-6.9, 2.2, -0.3}, surf("#1d2536", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .9})));
  for (int i = 0; i < 3; i++)
    s->add(box({.7, .9, .06}, {-8.6 + i * 1.7, 2.6, -0.1}, surf((i % 2) ? "#3a3450" : "#2c3448", {.pattern = Pat::None, .rough = .5, .emit = (i % 2) ? .25 : .08, .emitCol = "#8a7ab8", .key = "sfnb" + std::to_string(i)})));
  for (double x : {-2.2, 2.2}) s->add(mesh(cylinderGeo(.09, .11, .75, 10), stone, {x, .375, 2.6}));
  w.add(bake(s));
}

W shopFrontWorld() {
  auto w = rainWorld();
  buildShopFront(*w);
  w->lamps = {
    {{0, 2.5, 0.9}, hex("#ffb25e"), 2.6, 7},
    {{2.35, 1.8, 0.7}, hex("#ffc27a"), 1.2, 5},
    {{-3.5, 2.6, 3.0}, hex("#8aa4e8"), .5, 8},
  };
  addPuddle(*w, {0.3, 0.012, 2.4}, 1.15, 3);
  w->nearShadow = {{0, 0.5, 1.0}, 12};
  return w;
}

void buildHomeFront(World& w) {
  Mat wallM = surf("#3c3044", {.pattern = Pat::Paint, .w = 1.4, .h = .6, .rough = .88});
  Mat wood = surf("#4a2c22", {.pattern = Pat::Planks, .w = 1.1, .h = .22, .rough = .6});
  Mat dark = surf("#141018", {.pattern = Pat::None, .rough = .7});
  Mat stone = surf("#4a4456", {.pattern = Pat::Block, .w = .9, .h = .45, .rough = .8});
  Mat pave = surf("#333a4e", {.pattern = Pat::Paving, .w = 1.1, .h = .8, .rough = .35, .ink = .3});
  N s = group();
  s->add(box({15, .3, 9}, {0, -.15, 4.0}, pave));
  s->add(box({8.0, 4.2, .4}, {0, 2.1, 0}, wallM));
  s->add(box({8.4, .28, .55}, {0, 4.05, 0.1}, stone));
  s->add(box({1.15, 2.3, .12}, {-0.4, 1.15, 0.16}, dark));
  for (double x : {-1.04, 0.24}) s->add(box({.13, 2.4, .18}, {x, 1.2, 0.24}, wood, {.r = .02}));
  s->add(box({1.42, .15, .18}, {-0.4, 2.42, 0.24}, wood, {.r = .02}));
  N door = group();
  door->add(box({1.0, 2.24, .07}, {-0.4, 1.12, 0.2}, wood, {.r = .02}));
  door->add(mesh(sphereGeo(.045, 10, 8), surf("#b9893d", {.pattern = Pat::None, .rough = .35, .metal = .5}), {0.0, 1.05, 0.27}));
  door->add(box({.55, .38, .03}, {-0.4, 1.72, 0.24}, dark, {.r = .02}));
  s->add(door);
  for (double x : {-2.7, 2.0}) {
    s->add(box({1.45, 1.35, .1}, {x, 1.95, 0.16}, dark));
    N gl = mesh(planeGeo(1.3, 1.2), surf("#ffbe68", {.pattern = Pat::None, .rough = .4, .emit = .8, .emitCol = "#ffab4a", .key = "hfwin" + std::to_string((int)x)}), {x, 1.95, 0.22});
    gl->cast = false;
    s->add(gl);
    s->add(box({.06, 1.22, .06}, {x, 1.95, 0.26}, wood));
    s->add(box({1.32, .06, .06}, {x, 1.95, 0.26}, wood));
    s->add(box({1.5, .1, .22}, {x, 1.24, 0.24}, stone, {.r = .02}));
  }
  s->add(box({.05, .42, .05}, {-0.4, 2.72, 0.3}, dark));
  s->add(mesh(coneGeo(.15, .18, 14, true), dark, {-0.4, 2.5, 0.36}));
  s->add(mesh(sphereGeo(.08, 12, 8), glowMat("#ffbe68", 1.6), {-0.4, 2.4, 0.36}));
  s->add(decal(smallTagTex("7", "", "#241a34", "#f7d48a"), .3, .18, {0.62, 1.95, 0.22}, {.rough = .8, .emit = .1}));
  s->add(box({1.7, .13, .55}, {-0.4, .065, 0.55}, stone, {.r = .02}));
  s->add(tree({-3.6, 0, 1.9}, {.h = 3.8, .seed = 5, .detail = .7}));
  s->add(mesh(cylinderGeo(.09, .11, .75, 10), stone, {2.6, .375, 2.8}));
  w.add(bake(s));
}

W homeFrontWorld() {
  auto w = rainWorld();
  buildHomeFront(*w);
  w->lamps = {
    {{-0.4, 2.4, 0.9}, hex("#ffb25e"), 2.4, 7},
    {{2.0, 1.95, 0.7}, hex("#ffc27a"), 1.1, 5},
    {{-2.7, 1.95, 0.7}, hex("#ffc27a"), 1.1, 5},
  };
  addPuddle(*w, {-1.5, 0.012, 2.6}, 1.2, 4);
  w->nearShadow = {{-0.4, 0.5, 1.2}, 12};
  return w;
}

// ---------------------------------------------------------------- the memory: a golden afternoon

W memoryWorld() {
  auto w = std::make_shared<World>("golden");
  w->sun({0.68, 0.42, 0.55});
  Look& L = w->look;
  L.bloom = .5; L.bloomAt = 1.5; L.sat = 1.14; L.vig = .15;
  breathe(*w, {.place = "city", .time = "golden"});
  Mat ground = surf("#9a7448", {.pattern = Pat::Dirt, .w = 1.6, .h = 1.6, .rough = .9});
  Mat grass = surf("#7a8a3a", {.pattern = Pat::Grass, .w = .8, .h = .8, .rough = .95});
  Mat wood = surf("#6b4d36", {.pattern = Pat::Planks, .w = 1.4, .h = .2, .rough = .65});
  Mat brick = surf("#8a5a4a", {.pattern = Pat::Brick, .w = .6, .h = .22, .rough = .85});
  N s = group();
  s->add(box({16, .2, 12}, {0, -.1, 0}, grass));
  s->add(box({4.2, .04, 12}, {0.4, .02, 0}, ground));
  s->add(box({1.7, .07, .45}, {-2.3, .45, -1.9}, wood, {.r = .02}));
  s->add(box({1.7, .5, .07}, {-2.3, .78, -2.12}, wood, {.r = .02}));
  for (double dx : {-0.75, 0.75}) s->add(box({.08, .45, .4}, {-2.3 + dx, .22, -1.9}, surf("#3a3a44", {.pattern = Pat::None, .rough = .5, .metal = .4})));
  s->add(box({11, .85, .35}, {0, .42, -4.3}, brick, {.r = .02}));
  s->add(box({11.3, .12, .5}, {0, .9, -4.3}, surf("#a89a86", {.pattern = Pat::None, .rough = .8}), {.r = .02}));
  w->add(bake(s));
  w->add(tree({3.1, 0, -2.8}, {.h = 4.4, .seed = 3, .detail = .8}));
  w->add(tree({-4.8, 0, -3.4}, {.h = 5.2, .seed = 7, .detail = .6}));
  w->lamps = {{{0.4, 2.0, 1.5}, hex("#ffcf8a"), .8, 8}};
  w->nearShadow = {{0.2, 0.6, 0.4}, 12};
  return w;
}

// ================================================================ the shots

std::shared_ptr<World> shopOpenShot() {
  ShopCast s = shopCast();
  s.kamal->key({.t = 0.9, .dur = 0.3, .gaze = vec2{-0.2, -0.1}, .tilt = 2}).blink({0.6, 1.5});
  s.merchant->key({.t = 0.8, .dur = 0.2, .tilt = -2}).blink({1.1});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {1.75, 1.62, 3.15}, .look = vec3{0.05, 1.32, -1.55}, .fov = 72},
      {.t = 2.0, .p = {0.9, 1.44, 1.0}, .look = vec3{0.0, 1.3, -1.7}, .fov = 63, .move = 1.9, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> fiftyShot() {
  ShopCast s = shopCast();
  addCash(*s.w, {0.75, 1.135, -1.32}, 1.0);
  addPriceTag(*s.w, {1.55, 0.62, -1.085});
  s.merchant->key({.t = 0.3, .dur = 0.12, .face = "talk", .talk = "calm"})
               .key({.t = 1.15, .dur = 0.16, .face = "smug", .pose = "point", .yaw = 0.3, .talk = "off"});
  s.kamal->key({.t = 0.7, .dur = 0.15, .face = "notice", .gaze = vec2{0.25, 0.55}})
               .key({.t = 1.35, .dur = 0.12, .face = "nervous", .sweat = 0.6}).blink({0.5, 1.6});
  s.merchant->blink({0.9});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {2.6, 1.5, 1.2}, .look = vec3{0.1, 1.28, -1.6}, .fov = 72},
      {.t = 1.5, .p = {2.0, 1.42, 0.5}, .look = vec3{0.2, 1.2, -1.5}, .fov = 64, .move = 1.4, .ease = "soft", .creep = 0.04}});
  return s.w;
}

std::shared_ptr<World> merchantWarnShot() {
  ShopCast s = shopCast();
  s.merchant->key({.t = 0, .dur = 0.05, .face = "talk", .brows = "stern", .talk = "calm"})
               .key({.t = 1.9, .dur = 0.14, .face = "stern", .pose = "point", .yaw = 0.15, .talk = "off"})
               .key({.t = 2.4, .dur = 0.15, .face = "smug", .tilt = 3}).blink({0.7, 1.8});
  s.kamal->key({.t = 0.9, .dur = 0.1, .face = "notice", .gaze = vec2{-0.6, 0}})
               .key({.t = 1.6, .dur = 0.12, .face = "nervous", .sweat = 1, .shake = 0.6})
               .key({.t = 2.6, .dur = 0.12, .face = "nervousPeak"}).blink({0.5, 1.6, 2.7});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {1.15, 1.5, -1.85}, .look = vec3{-0.5, 1.5, -2.35}, .fov = 60, .creep = 0.04},
      {.t = 2.6, .p = {1.75, 1.45, -0.75}, .look = vec3{0.6, 1.43, -0.4}, .fov = 58, .move = 1.0, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> kamalChoiceShot() {
  ShopCast s = shopCast();
  s.w->add(decal(debtTex(), .82, .565, {2.9, 0.9, -3.87}, {.rough = .8, .emit = .15}));
  s.merchant->key({.t = 1.1, .dur = 0.12, .face = "talk", .talk = "calm"})
               .key({.t = 2.2, .dur = 0.12, .face = "smug", .talk = "off"}).blink({0.6});
  s.kamal->key({.t = 0.25, .dur = 0.15, .face = "suspicious", .gaze = vec2{0.8, 0.15}})
               .key({.t = 1.0, .dur = 0.15, .face = "nervous", .gaze = vec2{-0.5, 0}})
               .key({.t = 1.7, .dur = 0.14, .face = "stern", .tilt = 6})
               .key({.t = 1.95, .dur = 0.12, .tilt = -2})
               .key({.t = 2.25, .dur = 0.15, .lean = 4}).blink({0.7, 1.9});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {1.9, 1.3, -1.3}, .look = vec3{2.9, 0.95, -3.85}, .fov = 58, .creep = 0.05},
      {.t = 1.6, .p = {1.55, 1.42, 0.75}, .look = vec3{0.6, 1.4, -0.36}, .fov = 60, .move = 0.9, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> merchantAskShot() {
  ShopCast s = shopCast();
  s.w->add(orbNode({0.9, 1.27, -1.35}, "#ffd36a", 0.13));
  s.w->add(decal(smallTagTex("DAY 1", "FIRST CARRY", "#241a34", "#f7d48a"), .42, .245, {1.05, 1.145, -1.18}, {.rot = {-PI / 2, 0, 0.12}, .rough = .85, .emit = .1}));
  s.merchant->key({.t = 0.1, .dur = 0.1, .face = "talk", .talk = "calm"})
               .key({.t = 0.85, .dur = 0.16, .pose = "point", .yaw = 0.6, .pitch = 0.35})
               .key({.t = 1.6, .dur = 0.12, .face = "smug", .talk = "off"}).blink({0.5});
  s.kamal->key({.t = 0.5, .dur = 0.15, .face = "notice", .gaze = vec2{0.2, 0.8}, .pitch = 0.25}).blink({1.0});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {1.3, 1.5, 1.15}, .look = vec3{-0.3, 1.3, -1.9}, .fov = 66},
      {.t = 1.7, .p = {1.15, 1.42, -0.15}, .look = vec3{0.9, 1.28, -1.35}, .fov = 52, .move = 0.9, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> kamalSilentShot() {
  ShopCast s = shopCast();
  s.kamal->key({.t = 0, .dur = 0.05, .face = "dazed", .gaze = vec2{0, 0.8}, .pitch = 0.3})
               .key({.t = 0.6, .dur = 0.2, .tilt = 4}).blink({0.45});
  s.merchant->key({.t = 0.7, .dur = 0.15, .tilt = 4}).blink({0.9});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {1.35, 1.44, 0.62}, .look = vec3{0.58, 1.45, -0.36}, .fov = 58, .roll = 0.015, .creep = 0.07}});
  return s.w;
}

std::shared_ptr<World> signLeaveShot() {
  auto w = shopWorld();
  auto kamal = addActor(*w, "kamal", {1.15, 0, -0.5}, 0.15, 0.25);
  auto merchant = addActor(*w, "merchant", {-0.8, 0, -2.35}, 0.3, 0.35);
  kamal->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"})
        .key({.t = 0.28, .dur = 0.62, .ease = "linear", .at = vec3{1.6, 0, 3.2}, .walk = 1});
  merchant->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed"})
            .key({.t = 0.35, .dur = 0.2, .face = "deadpan", .yaw = -0.45}).blink({0.6});
  addContract(*w, {0.9, 1.135, -1.35}, 1.0);
  N sig = decal(signatureTex(), .3, .115, {0.97, 1.147, -1.355}, {.rough = .86, .emit = .1});
  sig->visible = false;
  w->add(sig);
  auto star = std::make_shared<Star>(6, true, "#ffe9b0");
  w->add(star->node);
  w->tick([=](double t, World& q) { sig->visible = t > 0.26; });
  w->lateTick([=](double t, World& q) { star->show(flashAt(t, 0.26), {0.97, 1.2, -1.36}, 0.24, q); });
  kamal->live(*w);
  merchant->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {2.2, 1.5, 1.9}, .look = vec3{1.0, 1.2, -0.8}, .fov = 68, .creep = 0.03}});
  return w;
}

std::shared_ptr<World> payDebtsShot() {
  ShopCast s = shopCast();
  s.w->add(decal(debtTex(), .82, .565, {2.9, 0.9, -3.87}, {.rough = .8, .emit = .15}));
  N stamp = decal(paidTex(), .6, .36, {2.9, 0.95, -3.84}, {.rough = .8, .emit = .12});
  stamp->visible = false;
  s.w->add(stamp);
  addCash(*s.w, {1.3, 1.135, -1.3}, 1.0);
  auto star = std::make_shared<Star>(6, true, "#ffd9a0");
  s.w->add(star->node);
  s.kamal->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed"}).blink({0.5});
  s.merchant->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .tilt = 3}).blink({0.4});
  s.w->tick([=](double t, World& q) { stamp->visible = t > 0.16; });
  s.w->lateTick([=](double t, World& q) { star->show(flashAt(t, 0.16), {2.9, 0.95, -3.8}, 0.34, q); });
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {2.4, 1.35, -0.6}, .look = vec3{2.9, 0.95, -3.85}, .fov = 58},
      {.t = 0.5, .p = {2.7, 1.1, -2.0}, .look = vec3{2.9, 0.92, -3.86}, .fov = 50, .move = 0.45, .ease = "snap", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> sleepShot() {
  auto w = bedroomWorld();
  auto kamal = addActor(*w, "kamal", {0.3, 0.52, -0.95}, 0.35, 0.3, 1, true);
  kamal->key({.t = 0, .dur = 0, .face = "asleep", .pose = "driveFront"})
        .key({.t = 0.3, .dur = 0.4, .tilt = 12, .pitch = 0.25});
  kamal->live(*w);
  N zzz = mesh(planeGeo(.55, .4), surf("#ffffff", {.pattern = Pat::None, .rough = .8, .emit = .5, .map = zzzTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "zzzcard"}), {0.78, 1.72, -0.8});
  zzz->order = 6;
  zzz->cast = false;
  w->add(zzz);
  w->tick([=](double t, World& q) { zzz->pos.y = 1.72 + 0.045 * std::sin(2.2 * t); zzz->rot = quat::axis({0, 0, 1}, 0.06 * std::sin(1.3 * t)); });
  w->camera = cameraPath({
      {.t = 0, .p = {0.9, 1.5, 1.9}, .look = vec3{0.05, 1.05, -1.2}, .fov = 64},
      {.t = 1.2, .p = {0.55, 1.35, 0.7}, .look = vec3{0.1, 1.1, -1.1}, .fov = 58, .move = 1.1, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> daughterArrivesShot() {
  auto w = livingWorld(false);
  auto kamal = addActor(*w, "kamal", {-1.4, 0, -1.95}, 0.3, 0.35);
  auto daughter = addActor(*w, "daughter", {3.4, 0, 0.9}, -2.07, 0.2);
  kamal->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{0.5, 0.1}})
        .key({.t = 0.85, .dur = 0.12, .face = "notice", .gaze = vec2{0.75, 0}})
        .key({.t = 1.6, .dur = 0.2, .face = "content", .tilt = 3}).blink({0.4, 1.2});
  daughter->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
            .key({.t = 0.05, .dur = 1.55, .ease = "linear", .at = vec3{0.75, 0, -0.55}, .walk = 1})
            .key({.t = 1.7, .dur = 0.2, .tilt = 4}).blink({0.8, 1.5});
  N baby = babyProp();
  baby->pos = {0.77, 1.15, -0.35};
  w->add(baby);
  w->tick([=](double t, World& q) { baby->pos = daughter->placeAt(t) + vec3{0.02, 1.15, 0.2}; });
  kamal->live(*w);
  daughter->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {2.6, 1.5, 3.4}, .look = vec3{0.6, 1.15, -0.9}, .fov = 70},
      {.t = 1.7, .p = {1.5, 1.42, 1.7}, .look = vec3{0.3, 1.2, -1.2}, .fov = 62, .move = 1.6, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> daughterAskShot() {
  auto w = livingWorld(false);
  auto kamal = addActor(*w, "kamal", {-1.4, 0, -1.95}, 0.3, 0.35);
  auto daughter = addActor(*w, "daughter", {0.75, 0, -0.55}, -0.5, 0.5);
  kamal->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{-0.1, -0.05}})
        .key({.t = 1.9, .dur = 0.12, .face = "notice"})
        .key({.t = 3.0, .dur = 0.15, .gaze = vec2{0.05, 0.5}, .pitch = 0.1}).blink({1.0, 2.4});
  daughter->key({.t = 0, .dur = 0, .face = "talk", .pose = "relaxed", .gaze = vec2{-0.5, 0}, .talk = "calm"})
            .key({.t = 0.8, .dur = 0.2, .tilt = -4})
            .key({.t = 2.2, .dur = 0.15, .face = "happy", .talk = "off"})
            .key({.t = 2.4, .dur = 0.2, .gaze = vec2{0.25, 0.65}, .tilt = 6})
            .key({.t = 3.0, .dur = 0.2, .gaze = vec2{-0.5, -0.1}, .tilt = 0}).blink({0.6, 1.7, 2.9});
  N baby = babyProp();
  baby->pos = {0.77, 1.15, -0.35};
  w->add(baby);
  kamal->live(*w);
  daughter->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {1.1, 1.5, 1.35}, .look = vec3{0.72, 1.3, -0.55}, .fov = 64},
      {.t = 3.0, .p = {0.95, 1.42, 0.35}, .look = vec3{0.74, 1.3, -0.55}, .fov = 58, .creep = 0.06}});
  return w;
}

std::shared_ptr<World> kamalLooksShot() {
  auto w = livingWorld(false);
  auto kamal = addActor(*w, "kamal", {-1.4, 0, -1.95}, 0.3, 0.35);
  auto daughter = addActor(*w, "daughter", {0.75, 0, -0.55}, -0.5, 0.5);
  kamal->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.55, -0.1}})
        .key({.t = 0.45, .dur = 0.15, .gaze = vec2{0.35, 0.7}, .pitch = 0.2})
        .key({.t = 0.95, .dur = 0.12, .face = "dazed"})
        .key({.t = 1.2, .dur = 0.15, .face = "notice", .gaze = vec2{0.45, 0.1}, .pitch = 0}).blink({0.3, 0.85});
  daughter->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}).blink({0.7});
  N baby = babyProp();
  baby->pos = {0.77, 1.15, -0.35};
  w->add(baby);
  kamal->live(*w);
  daughter->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {-0.35, 1.42, -0.35}, .look = vec3{-1.3, 1.26, -2.3}, .fov = 62},
      {.t = 1.2, .p = {-0.55, 1.38, -0.75}, .look = vec3{-1.35, 1.27, -2.35}, .fov = 58, .move = 1.1, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> emptyMindShot() {
  auto w = livingWorld(false);
  auto kamal = addActor(*w, "kamal", {-1.4, 0, -1.95}, 0.3, 0.35);
  auto daughter = addActor(*w, "daughter", {0.75, 0, -0.55}, -0.5, 0.5);
  kamal->key({.t = 0, .dur = 0, .face = "dazed", .pose = "relaxed", .gaze = vec2{0, 0.3}})
        .key({.t = 0.5, .dur = 0.2, .dart = vec2{0.6, -0.3}})
        .key({.t = 1.2, .dur = 0.2, .gaze = vec2{-0.4, 0.2}})
        .key({.t = 1.5, .dur = 0.2, .gaze = vec2{0.3, 0.1}}).blink({0.4, 1.1});
  daughter->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}).blink({0.8});
  N baby = babyProp();
  baby->pos = {0.77, 1.15, -0.35};
  w->add(baby);
  N bubble = mesh(planeGeo(0.72, .55), surf("#ffffff", {.pattern = Pat::None, .rough = .8, .emit = .3, .map = bubbleTex(), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "bubblecard"}), {-1.25, 2.1, -2.05});
  bubble->order = 6;
  bubble->cast = false;
  bubble->visible = false;
  w->add(bubble);
  w->tick([=](double t, World& q) {
    bubble->visible = t > 0.35;
    double s = track({{0.35, 0.0}, {0.55, 1.15}, {0.75, 1.0}}, t);
    bubble->scl = {s, s, 1};
  });
  kamal->live(*w);
  daughter->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-0.05, 1.4, -0.75}, .look = vec3{-1.25, 1.45, -2.25}, .fov = 58, .creep = 0.06}});
  return w;
}

std::shared_ptr<World> runRainShot() {
  auto w = rainWorld();
  w->add(cityStreet());
  w->add(parked({{-9, 0, 4.35, 0, "#1f4fa8", "sedan"}, {7, 0, 4.35, 0, "#8a1a26", "estate"}}));
  w->lamps = {
    {{-3, 2.7, 6.6}, hex("#ffc070"), 3.0, 9},
    {{0.5, 2.7, 6.6}, hex("#ffc070"), 3.0, 9},
    {{-1.5, 2.7, -6.4}, hex("#a8c4ff"), 1.2, 8},
  };
  addPuddle(*w, {-2, WALK_Y + 0.012, 6.9}, 1.1, 4);
  addPuddle(*w, {2, 0.012, 1.5}, 1.3, 2);
  auto kamal = addActor(*w, "kamal", {-4.6, WALK_Y, 7.55}, PI / 2, 0.2);
  kamal->key({.t = 0, .dur = 0, .face = "panic", .pose = "relaxed", .lean = 7, .wind = 0.5})
        .key({.t = 0.02, .dur = 1.25, .ease = "linear", .at = vec3{1.2, WALK_Y, 7.55}, .walk = 1}).blink({0.6});
  kamal->live(*w);
  w->nearShadow = {{-1, 0.5, 7}, 14};
  w->camera = [=](double t, Camera& c) {
    vec3 p = kamal->placeAt(t);
    c.pos = {p.x + 1.1, 1.42, p.z - 2.3};
    c.lookAt({p.x - 0.4, 1.3, p.z + 0.1});
    c.fov = 70;
  };
  return w;
}

std::shared_ptr<World> bangDoorShot() {
  auto w = shopFrontWorld();
  N door = shopDoor(*w, false);
  auto kamal = addActor(*w, "kamal", {-2.6, 0, 1.9}, 1.96, 0.25);
  kamal->key({.t = 0, .dur = 0, .face = "panic", .pose = "relaxed", .wind = 0.5})
        .key({.t = 0.02, .dur = 0.62, .ease = "linear", .at = vec3{-0.25, 0, 0.95}, .walk = 1})
        .key({.t = 0.68, .dur = 0.1, .lean = 10, .sweat = 1, .shake = 1}).blink({0.4});
  kamal->press(0.78, {0.3, 1.32, 0.34}, 0.1);
  kamal->press(0.98, {0.3, 1.32, 0.34}, 0.1);
  kamal->press(1.18, {-0.32, 1.2, 0.34}, 0.1, 0.28, true);
  kamal->press(1.38, {-0.32, 1.2, 0.34}, 0.1, 0.28, true);
  kamal->press(1.58, {0.3, 1.32, 0.34}, 0.1);
  kamal->press(1.74, {0.3, 1.32, 0.34}, 0.1);
  kamal->live(*w);
  static const double kt[] = {0.78, 0.98, 1.18, 1.38, 1.58, 1.74};
  w->tick([=](double t, World& q) {
    double r = 0;
    for (double k : kt) if (t >= k) r = std::max(r, 0.018 * std::sin(75 * (t - k)) * std::exp(-9 * (t - k)));
    door->pos = {-0.55 + r * 0.5, 0, 0.22};
  });
  auto path = cameraPath({
      {.t = 0, .p = {3.2, 1.55, 3.6}, .look = vec3{0.1, 1.6, 0.4}, .fov = 70},
      {.t = 1.5, .p = {2.0, 1.45, 2.2}, .look = vec3{0.0, 1.5, 0.45}, .fov = 66, .move = 1.4, .ease = "soft", .creep = 0.04}});
  w->camera = [=](double t, Camera& c) {
    path(t, c);
    double k = 0;
    for (double kk : kt) if (t >= kk) k += 0.02 * std::sin(50 * (t - kk)) * std::exp(-7 * (t - kk));
    c.pos = c.pos + vec3{k * 0.5, k, 0};
  };
  return w;
}

std::shared_ptr<World> pleadShot() {
  auto w = shopFrontWorld();
  shopDoor(*w, true);
  auto merchant = addActor(*w, "merchant", {0.35, 0, -0.5}, 0.15, 0.35);
  auto kamal = addActor(*w, "kamal", {0.55, 0, 1.0}, PI + 0.25, 0.3);
  merchant->key({.t = 0, .dur = 0, .face = "stern", .pose = "pockets"})
            .key({.t = 1.5, .dur = 0.15, .face = "smug", .tilt = 4}).blink({0.8});
  kamal->key({.t = 0, .dur = 0, .face = "panic", .pose = "relaxed", .lean = 8, .sweat = 1, .shake = 0.8, .wind = 0.5, .talk = "worried"})
        .key({.t = 1.4, .dur = 0.15, .lean = 12})
        .key({.t = 1.9, .dur = 0.12, .face = "nervousPeak"}).blink({0.5, 1.4});
  N deed = mesh(planeGeo(.4, .235), surf("#ffffff", {.pattern = Pat::None, .rough = .8, .emit = .25, .map = smallTagTex("HOUSE", "DEED", "#241a34", "#f7d48a"), .blend = Blend::Alpha, .depthWrite = false, .offset = -1, .key = "deedcard"}), {0.62, 1.24, 0.78});
  deed->rot = euler(0, -0.35, 0.08);
  deed->order = 6;
  deed->cast = false;
  deed->visible = false;
  w->add(deed);
  w->tick([=](double t, World& q) { deed->visible = t > 0.62; deed->pos.y = 1.24 + 0.02 * std::sin(3 * t); });
  w->lamps.push_back({{0, 2.2, -0.8}, hex("#ffb25e"), 2.0, 6});
  merchant->live(*w);
  kamal->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {2.9, 1.5, 3.1}, .look = vec3{0.2, 1.3, 0.2}, .fov = 70},
      {.t = 2.0, .p = {1.9, 1.42, 1.9}, .look = vec3{0.15, 1.32, 0.0}, .fov = 62, .move = 1.9, .ease = "soft", .creep = 0.04}});
  return w;
}

std::shared_ptr<World> tooLateShot() {
  ShopCast s = shopCast();
  s.w->add(decal(smallTagTex("SOLD", "DAY 1", "#5a1418", "#ffd9a0"), .5, .29, {0.9, 1.145, -1.45}, {.rot = {-PI / 2, 0, -0.08}, .rough = .8, .emit = .18}));
  s.merchant->key({.t = 0, .dur = 0.05, .face = "talk", .talk = "calm"})
               .key({.t = 1.3, .dur = 0.16, .face = "smug", .pose = "shrug", .talk = "off"})
               .key({.t = 2.0, .dur = 0.15, .tilt = 5}).blink({0.7, 1.8});
  s.kamal->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed", .sweat = 1, .shake = 1, .wind = 0.4})
            .key({.t = 1.5, .dur = 0.2, .face = "dazed", .gaze = vec2{0, 0.4}})
            .key({.t = 2.1, .dur = 0.15, .face = "nervousPeak"}).blink({0.4});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {0.9, 1.48, -0.75}, .look = vec3{-0.65, 1.5, -2.35}, .fov = 60},
      {.t = 2.2, .p = {1.35, 1.35, -0.35}, .look = vec3{0.9, 1.16, -1.45}, .fov = 54, .move = 0.9, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> whoBoughtShot() {
  ShopCast s = shopCast();
  s.merchant->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed"})
               .key({.t = 0.55, .dur = 0.12, .face = "talk", .talk = "calm"}).blink({0.3});
  s.kamal->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed", .gaze = vec2{-0.7, 0}, .sweat = 1, .shake = 1})
            .key({.t = 0.3, .dur = 0.1, .face = "terror", .talk = "worried"})
            .key({.t = 0.8, .dur = 0.12, .talk = "off"}).blink({0.25});
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {1.35, 1.44, 0.45}, .look = vec3{0.72, 1.44, -0.42}, .fov = 56, .roll = 0.02, .creep = 0.1}});
  return s.w;
}

std::shared_ptr<World> goldWomanShot() {
  ShopCast s = shopCast();
  addGold(*s.w, {0.15, 1.135, -1.38}, 1.0);
  auto star = std::make_shared<Star>(7, true, "#ffe9b0");
  s.w->add(star->node);
  s.merchant->key({.t = 0, .dur = 0.05, .face = "talk", .talk = "calm"})
               .key({.t = 0.85, .dur = 0.16, .pose = "point", .yaw = 0.2, .pitch = 0.25})
               .key({.t = 1.65, .dur = 0.14, .face = "smug", .pose = "relaxed", .talk = "off"}).blink({0.6});
  s.kamal->key({.t = 0, .dur = 0, .face = "notice", .gaze = vec2{-0.2, 0.6}})
            .key({.t = 0.75, .dur = 0.12, .face = "shock"})
            .key({.t = 1.45, .dur = 0.2, .face = "sad", .gaze = vec2{0, 0.2}}).blink({0.5, 1.3});
  s.w->lateTick([=](double t, World& q) { star->show(std::max(flashAt(t, 0.45), flashAt(t, 1.05)), {0.15, 1.32, -1.38}, 0.32, q); });
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({
      {.t = 0, .p = {1.5, 1.62, -0.15}, .look = vec3{-0.35, 1.35, -2.0}, .fov = 62},
      {.t = 1.7, .p = {0.9, 1.55, -0.75}, .look = vec3{-0.55, 1.48, -2.35}, .fov = 58, .move = 0.85, .ease = "soft", .creep = 0.05}});
  return s.w;
}

std::shared_ptr<World> homeReturnShot() {
  auto w = homeFrontWorld();
  auto kamal = addActor(*w, "kamal", {-4.4, 0, 3.6}, 2.17, 0.25);
  kamal->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .wind = 0.6})
        .key({.t = 0.02, .dur = 1.13, .ease = "linear", .at = vec3{-0.35, 0, 0.95}, .walk = 1})
        .key({.t = 1.16, .dur = 0.12, .face = "dazed", .gaze = vec2{0, 0.3}}).blink({0.5});
  kamal->live(*w);
  w->camera = [=](double t, Camera& c) {
    vec3 p = kamal->placeAt(t);
    c.pos = {p.x + 1.6, 1.45, p.z + 2.3};
    c.lookAt({p.x - 0.3, 1.25, p.z - 0.2});
    c.fov = 68;
  };
  return w;
}

std::shared_ptr<World> firstLookShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {2.2, 0, 1.3}, -2.3, 0.3);
  auto wife = addActor(*w, "wife", {-1.0, 0, -1.5}, 0.55, 0.45);
  kamal->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed", .gaze = vec2{-0.1, 0.05}, .wind = 0.5})
        .key({.t = 0.65, .dur = 0.1, .face = "shock"})
        .key({.t = 1.15, .dur = 0.15, .gaze = vec2{-0.15, 0.5}}).blink({0.4});
  wife->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"})
        .key({.t = 0.9, .dur = 0.2, .tilt = -3}).blink({0.6});
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {3.1, 1.5, 2.6}, .look = vec3{-0.7, 1.25, -1.2}, .fov = 68},
      {.t = 1.3, .p = {2.2, 1.45, 1.6}, .look = vec3{-0.9, 1.22, -1.45}, .fov = 62, .move = 1.2, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> emptyWristShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {1.6, 0, 0.9}, -2.35, 0.3);
  auto wife = addActor(*w, "wife", {-0.9, 0, -1.5}, 0.5, 0.45);
  N hand = handProp(0.46, 0.28);
  hand->pos = {-0.62, 1.02, -1.28};
  hand->visible = false;
  w->add(hand);
  w->lamps.push_back({{-0.5, 1.5, -0.9}, hex("#ffd9a0"), 0.8, 3});
  wife->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"})
        .key({.t = 0.6, .dur = 0.15, .gaze = vec2{0.35, 0.5}}).blink({0.5, 1.5});
  kamal->key({.t = 0, .dur = 0, .face = "shock", .pose = "relaxed", .gaze = vec2{-0.25, 0.3}})
        .key({.t = 1.25, .dur = 0.2, .face = "notice"}).blink({0.5, 1.5});
  w->tick([=](double t, World& q) {
    hand->visible = t > 0.48;
    hand->pos.y = 1.02 + track({{0.48, 0.0}, {0.9, 0.2}}, t);
  });
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {1.1, 1.45, 0.75}, .look = vec3{-0.75, 1.25, -1.4}, .fov = 62},
      {.t = 1.6, .p = {0.3, 1.32, -0.4}, .look = vec3{-0.62, 1.18, -1.28}, .fov = 52, .move = 1.5, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> youBoughtShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {1.5, 0, 0.95}, -2.3, 0.3);
  auto wife = addActor(*w, "wife", {-0.95, 0, -1.45}, 0.55, 0.45);
  N hand = handProp(0.44, 0.268);
  hand->pos = {-0.62, 1.22, -1.28};
  w->add(hand);
  kamal->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed", .gaze = vec2{-0.35, 0.2}})
        .key({.t = 0.42, .dur = 0.08, .face = "shock", .pop = 0.6})
        .key({.t = 0.62, .dur = 0.15, .pose = "point", .yaw = -0.4})
        .key({.t = 1.15, .dur = 0.2, .face = "stern"}).blink({0.3});
  wife->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"})
        .key({.t = 0.6, .dur = 0.2, .tilt = 4}).blink({0.8});
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {2.3, 1.48, 2.2}, .look = vec3{0.1, 1.25, -0.9}, .fov = 66},
      {.t = 1.4, .p = {1.7, 1.42, 1.35}, .look = vec3{-0.35, 1.25, -1.25}, .fov = 60, .move = 1.3, .ease = "soft", .creep = 0.05}});
  return w;
}

std::shared_ptr<World> wifeTruthShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {1.5, 0, 0.95}, -2.35, 0.3);
  auto wife = addActor(*w, "wife", {-0.95, 0, -1.45}, 0.6, 0.4);
  N hand = handProp(0.44, 0.268);
  hand->pos = {-0.7, 1.08, -1.32};
  w->add(hand);
  wife->key({.t = 0, .dur = 0, .face = "talk", .pose = "relaxed", .gaze = vec2{0.15, -0.05}, .talk = "calm"})
        .key({.t = 1.4, .dur = 0.2, .face = "sad"})
        .key({.t = 2.0, .dur = 0.2, .face = "content", .tilt = 5})
        .key({.t = 2.3, .dur = 0.2, .lean = 2}).blink({0.5, 1.6, 2.3});
  kamal->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed", .gaze = vec2{-0.6, 0}})
        .key({.t = 1.5, .dur = 0.2, .face = "sad", .pitch = 0.1})
        .key({.t = 2.3, .dur = 0.2, .face = "notice"}).blink({0.7, 1.9});
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {0.25, 1.42, -0.25}, .look = vec3{-0.92, 1.33, -1.44}, .fov = 58},
      {.t = 2.0, .p = {-0.1, 1.38, -0.6}, .look = vec3{-0.94, 1.31, -1.45}, .fov = 55, .move = 1.9, .ease = "soft", .creep = 0.06}});
  return w;
}

std::shared_ptr<World> whatDidISayShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {1.4, 0, 0.8}, -2.4, 0.35);
  auto wife = addActor(*w, "wife", {-0.95, 0, -1.45}, 0.55, 0.45);
  N hand = handProp(0.44, 0.268);
  hand->pos = {-0.7, 1.08, -1.32};
  w->add(hand);
  kamal->key({.t = 0, .dur = 0, .face = "dazed", .pose = "relaxed", .gaze = vec2{0.2, -0.1}})
        .key({.t = 0.32, .dur = 0.12, .face = "notice", .pose = "think", .pitch = -0.08, .talk = "calm"})
        .key({.t = 0.8, .dur = 0.15, .tilt = 5}).blink({0.25});
  wife->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"}).blink({0.6});
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.5, 1.42, -0.1}, .look = vec3{1.38, 1.43, 0.78}, .fov = 56, .creep = 0.07}});
  return w;
}

std::shared_ptr<World> sheSaidShot() {
  auto w = livingWorld(true);
  auto kamal = addActor(*w, "kamal", {1.4, 0, 0.8}, -2.4, 0.35);
  auto wife = addActor(*w, "wife", {-0.95, 0, -1.45}, 0.6, 0.4);
  N hand = handProp(0.44, 0.268);
  hand->pos = {-0.7, 1.08, -1.32};
  w->add(hand);
  auto star = std::make_shared<Star>(7, true, "#ffe9b0");
  w->add(star->node);
  wife->key({.t = 0, .dur = 0, .face = "talk", .pose = "relaxed", .gaze = vec2{-0.15, -0.05}, .talk = "calm"})
        .key({.t = 0.55, .dur = 0.18, .face = "happy", .tilt = -4})
        .key({.t = 0.95, .dur = 0.16, .pose = "point", .yaw = 0.15}).blink({0.4, 1.1});
  kamal->key({.t = 0, .dur = 0, .face = "notice", .pose = "relaxed", .gaze = vec2{0.15, 0}})
        .key({.t = 0.85, .dur = 0.2, .face = "dazed", .pitch = 0.05})
        .key({.t = 1.25, .dur = 0.15, .face = "notice"}).blink({0.5});
  w->lateTick([=](double t, World& q) { star->show(track({{0.95, 0}, {1.12, 1}, {1.45, 0}}, t), {0.3, 1.5, -0.3}, 0.45, q); });
  kamal->live(*w);
  wife->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.5, 1.42, -0.1}, .look = vec3{-0.92, 1.33, -1.44}, .fov = 58, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> memoryShot() {
  auto w = memoryWorld();
  auto young = addActor(*w, "kamal_young", {0.2, 0, 0.4}, 0.3, 0.45);
  young->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
        .key({.t = 0.32, .dur = 0.1, .talk = "happy"})
        .key({.t = 0.95, .dur = 0.2, .tilt = -5})
        .key({.t = 1.75, .dur = 0.15, .gaze = vec2{0.25, 0.55}, .talk = "off"}).blink({0.7, 1.6});
  N baby = babyProp();
  baby->pos = {0.28, 1.17, 0.58};
  w->add(baby);
  auto star = std::make_shared<Star>(7, true, "#fff2c8");
  w->add(star->node);
  w->tick([=](double t, World& q) { q.flash = clamp(1 - t * 2.6, 0, 1) * 0.92; });
  w->lateTick([=](double t, World& q) { star->show(flashAt(t, 1.25), {0.28, 1.3, 0.62}, 0.42, q); });
  young->live(*w);
  w->camera = cameraPath({
      {.t = 0, .p = {1.5, 1.38, 3.5}, .look = vec3{0.22, 1.28, 0.4}, .fov = 66},
      {.t = 2.1, .p = {0.8, 1.44, 2.2}, .look = vec3{0.24, 1.32, 0.42}, .fov = 60, .move = 2.0, .ease = "soft", .creep = 0.06}});
  return w;
}

std::shared_ptr<World> loopShot() {
  ShopCast s = shopCast();
  s.kamal->live(*s.w);
  s.merchant->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {1.75, 1.62, 3.15}, .look = vec3{0.05, 1.32, -1.55}, .fov = 72}});
  return s.w;
}

}  // namespace

RK_SCENE(kamal) {
  return joinShots({
      {"shopOpen", D_shopOpen, shopOpenShot},
      {"fifty", D_fifty, fiftyShot},
      {"merchantWarn", D_merchantWarn, merchantWarnShot},
      {"kamalChoice", D_kamalChoice, kamalChoiceShot},
      {"merchantAsk", D_merchantAsk, merchantAskShot},
      {"kamalSilent", D_kamalSilent, kamalSilentShot},
      {"signLeave", D_signLeave, signLeaveShot},
      {"payDebts", D_payDebts, payDebtsShot},
      {"sleep", D_sleep, sleepShot},
      {"daughterArrives", D_daughterArrives, daughterArrivesShot},
      {"daughterAsk", D_daughterAsk, daughterAskShot},
      {"kamalLooks", D_kamalLooks, kamalLooksShot},
      {"emptyMind", D_emptyMind, emptyMindShot},
      {"runRain", D_runRain, runRainShot},
      {"bangDoor", D_bangDoor, bangDoorShot},
      {"plead", D_plead, pleadShot},
      {"tooLate", D_tooLate, tooLateShot},
      {"whoBought", D_whoBought, whoBoughtShot},
      {"goldWoman", D_goldWoman, goldWomanShot},
      {"homeReturn", D_homeReturn, homeReturnShot},
      {"firstLook", D_firstLook, firstLookShot},
      {"emptyWrist", D_emptyWrist, emptyWristShot},
      {"youBought", D_youBought, youBoughtShot},
      {"wifeTruth", D_wifeTruth, wifeTruthShot},
      {"whatDidISay", D_whatDidISay, whatDidISayShot},
      {"sheSaid", D_sheSaid, sheSaidShot},
      {"memory", D_memory, memoryShot},
      {"loop", D_loop, loopShot},
  });
}