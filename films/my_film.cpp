// Pigeon Panic: Ivy strolls past a bakery, pigeons burst up, she panics, Gus laughs, she recovers.
// Seconds inside every shot start at 0. Lengths and speeds: my_film_timing.txt
#include "kit.h"
using namespace rk;

namespace {
constexpr double Z = 7.2;     // shop-side pavement, in front of the bakery and socks shops

/** The sunny shopping street both shots share. */
std::shared_ptr<World> street() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look; L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"}; L.clouds = 0.42;
  breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->add(parked({{-16, 0, 4.35, 0, "#1f4fa8", "sedan"}, {-9, 0, 4.35, 0, "#d8d4cc", "van"}, {4, 0, 4.35, 0, "#8a1a26", "estate"}, {11, 0, 4.35, 0, "#2c8a86", "sedan"}}));
  walker(*w, "leo", {-14, WALK_Y, -7.4}, {-3, WALK_Y, -7.4}, 1.1);
  return w;
}
std::shared_ptr<Actor> person(World& w, const std::string& who, vec3 at, double base) {
  auto a = w.keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = base}));
  w.add(a->node); return a;
}

// ------------------------------------------------------------------ shot 1: the stroll and the scare
std::shared_ptr<World> walkShot() {
  auto w = street();
  auto a = person(*w, "ivy", {9.0, WALK_Y, Z}, PI / 2);
  a->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.001, .dur = 1.2, .ease = "linear", .at = vec3{11.15, WALK_Y, Z}, .walk = 1});     // 2.15 m in 1.2 s
  a->key({.t = 1.18, .dur = 0.08, .face = "spot", .gaze = vec2{0.15, -0.75}});                        // the birds burst up ahead
  a->key({.t = 1.3, .dur = 0.18, .ease = "back", .pitch = -0.38, .tilt = -3});
  a->key({.t = 1.62, .dur = 0.06, .face = "shock", .pop = 1});
  a->key({.t = 1.68, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = -5});
  a->blink({0.55, 1.58});
  a->live(*w);

  auto birds = w->keep(std::make_shared<Pigeons>(pigeons({{11.65, WALK_Y, 6.7}, {12.0, WALK_Y, 6.95}, {11.4, WALK_Y, 6.55}, {11.8, WALK_Y, 6.4}}, 3)));
  w->add(birds->node);
  w->tick([=](double t, World&) { birds->put(t, 1.12); });

  w->nearShadow = {{11.0, 0.5, Z}, 14}; w->farShadow.at = {9, 0, 0};
  w->camera = cameraPath({{.t = 0, .p = {11.4, 1.4, Z + 1.28}, .look = vec3{9.4, 1.25, Z}, .fov = 68},
                          {.t = 1.15, .p = {13.25, 1.4, Z + 1.25}, .look = vec3{11.3, 1.27, Z}, .fov = 68, .move = 1.15, .creep = 0.1, .ease = "soft"},
                          {.t = 1.9, .p = {13.55, 1.42, Z + 1.2}, .look = vec3{11.15, 1.32, Z}, .fov = 67, .move = 0.75, .creep = 0.14, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ shot 2: close on Ivy's panic, then the penny drops
std::shared_ptr<World> reactShot() {
  auto w = street();
  auto a = person(*w, "ivy", {11.15, WALK_Y, Z}, PI / 2);
  a->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .gaze = vec2{0.15, -0.6}, .pitch = -0.32, .tilt = -3, .lean = -5});
  a->key({.t = 0.3, .dur = 0.08, .face = "nervousPeak", .pop = 0.7});
  a->key({.t = 0.38, .dur = 0.16, .sweat = 1, .shake = 1.5});
  a->key({.t = 1.0, .dur = 0.1, .face = "spot", .gaze = vec2{0.2, 0.55}, .pitch = 0.28, .tilt = 2});
  a->key({.t = 1.12, .dur = 0.24, .ease = "soft", .pose = "slump", .lean = 0, .sweat = 0.4, .shake = 0});
  a->key({.t = 1.5, .dur = 0.12, .face = "laugh", .pose = "relaxed", .pitch = 0, .tilt = 4, .sweat = 0});
  a->blink({0.26, 0.92, 1.46});
  a->live(*w);

  auto birds = w->keep(std::make_shared<Pigeons>(pigeons({{9.4, WALK_Y, 8.3}, {8.9, WALK_Y, 8.0}, {9.9, WALK_Y, 8.7}, {8.6, WALK_Y, 8.5}}, 5)));
  w->add(birds->node);
  w->tick([=](double t, World&) { birds->put(t, 0.05); });

  w->nearShadow = {{11.15, 0.5, Z}, 12};
  w->camera = cameraPath({{.t = 0, .p = {12.35, 1.5, 5.45}, .look = vec3{11.15, 1.42, Z}, .fov = 68, .creep = 0.09}});
  return w;
}

// ------------------------------------------------------------------ shot 3: Gus at the bakery, laughing at her
std::shared_ptr<World> gusShot() {
  auto w = street();
  auto a = person(*w, "gus", {-1.7, WALK_Y, 8.2}, PI);
  a->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "pockets"});
  a->key({.t = 0.3, .dur = 0.1, .face = "notice", .gaze = vec2{0.65, 0}});
  a->key({.t = 0.42, .dur = 0.18, .ease = "back", .yaw = 0.45, .tilt = 4});
  a->key({.t = 0.75, .dur = 0.08, .face = "laugh", .pop = 0.5});
  a->key({.t = 0.88, .dur = 0.18, .ease = "back", .pose = "point", .yaw = 0.3, .tilt = -3, .talk = "happy"});
  a->key({.t = 1.7, .dur = 0.12, .face = "grin", .pose = "hipsHands", .yaw = 0.15, .tilt = 3, .talk = "off"});
  a->key({.t = 2.05, .dur = 0.1, .face = "happy", .pose = "relaxed"});
  a->blink({0.27, 1.62});
  a->live(*w);

  auto birds = w->keep(std::make_shared<Pigeons>(pigeons({{-2.9, WALK_Y, 6.95}, {-3.35, WALK_Y, 7.3}, {-2.55, WALK_Y, 6.55}}, 7)));
  w->add(birds->node);
  w->tick([=](double t, World&) { birds->put(t, 99); });

  w->nearShadow = {{-1.7, 0.5, 8.0}, 12};
  w->camera = cameraPath({{.t = 0, .p = {-1.05, 1.42, 5.6}, .look = vec3{-1.7, 1.28, 8.2}, .fov = 68, .creep = 0.12}});
  return w;
}

// ------------------------------------------------------------------ shot 4: Ivy recovers, a little embarrassed
std::shared_ptr<World> reliefShot() {
  auto w = street();
  auto a = person(*w, "ivy", {10.2, WALK_Y, 7.35}, -0.96);
  a->key({.t = 0, .dur = 0, .face = "relieved", .pose = "slump", .tilt = -3, .sweat = 0.4});
  a->key({.t = 0.42, .dur = 0.2, .ease = "soft", .face = "content", .pose = "stand", .tilt = 0, .sweat = 0, .pop = 0.4});
  a->key({.t = 0.78, .dur = 0.12, .face = "grin", .pose = "handOnHip", .tilt = 4});
  a->key({.t = 1.12, .dur = 0.16, .ease = "back", .face = "laugh", .pose = "wave", .talk = "happy"});
  a->key({.t = 1.85, .dur = 0.14, .face = "happy", .pose = "relaxed", .tilt = 3, .talk = "off"});
  a->blink({0.38, 1.06, 1.82});
  a->live(*w);

  w->nearShadow = {{10.2, 0.5, 7.35}, 12};
  w->camera = cameraPath({{.t = 0, .p = {8.25, 1.42, 8.7}, .look = vec3{10.2, 1.3, 7.35}, .fov = 68, .creep = 0.1}});
  return w;
}
}  // namespace

RK_SCENE(my_film) {
  Film f = joinShots({{"walk", 2.4, walkShot}, {"react", 2.2, reactShot}, {"gus", 2.2, gusShot}, {"relief", 2.3, reliefShot}});
  f.captions = {{"Morning", 0, 0.3}, {"stroll", 0.3, 0.6}, {"Nice", 0.6, 0.95}, {"day", 0.95, 1.25},
                {"Wait...", 1.25, 1.55}, {"Pigeons!", 1.55, 2.0}, {"Ahh!", 2.0, 2.4},
                {"Oh no!", 2.4, 2.9}, {"Help!", 2.9, 3.35}, {"They fly!", 3.35, 3.8}, {"Huh?", 3.8, 4.05},
                {"It's just", 4.05, 4.5}, {"a bird", 4.5, 5.1},
                {"Ha ha!", 5.1, 5.55}, {"Look", 5.55, 5.85}, {"at her!", 5.85, 6.25}, {"So funny!", 6.25, 6.65}, {"Ha ha!", 6.65, 7.0},
                {"Phew...", 7.0, 7.6}, {"All good", 7.6, 8.15}, {"Bye!", 8.15, 8.6}, {"Hehe", 8.6, 9.1}};
  return f;
}
