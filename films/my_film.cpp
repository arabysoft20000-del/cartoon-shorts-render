// Ivy strolls past the bakery, three pigeons at her feet take off, she panics and then laughs at herself.
// Seconds inside every shot start at 0. Lengths and speeds: my_film_timing.txt
#include "kit.h"
using namespace rk;

namespace {
const char* const WHO = "ivy";
constexpr double Z = -7.6;                                  // open square-side pavement, clear of street furniture
constexpr double SCARE = 1.55;                              // when the birds go up
constexpr double X = -3.0;                                  // open square-side pavement, clear of street furniture

std::shared_ptr<World> street() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.5, 0.8, -0.7});
  Look& L = w->look; L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"}; L.clouds = 0.4;
  breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->add(parked({{-9, 0, 4.35, 0, "#d8d4cc", "van"}, {3.5, 0, 4.35, 0, "#8a1a26", "estate"}}));
  walker(*w, "gus", {-13, WALK_Y, 7.2}, {-3, WALK_Y, 7.2}, 1.0);
  walker(*w, "leo", {-14, WALK_Y, -7.6}, {-7, WALK_Y, -7.6}, 1.1);
  w->nearShadow = {{X, 0.5, Z}, 12}; w->farShadow.at = {X - 8, 0, 0};
  return w;
}

std::shared_ptr<Actor> person(World& w, vec3 at, double base = PI / 2 + 0.25) {
  auto a = w.keep(std::make_shared<Actor>(WHO, ActorOpt{.at = at, .base = base})); w.add(a->node); return a;
}

// ------------------------------------------------------------------ shot 1: the stroll, then the birds go up
std::shared_ptr<World> walkShot() {
  auto w = street();
  auto birds = pigeons({{X - 0.8, WALK_Y, Z - 0.35}, {X - 0.25, WALK_Y, Z - 0.6}, {X + 0.25, WALK_Y, Z - 0.25}}, 3); w->add(birds.node);
  auto a = person(*w, {X - 1.5, WALK_Y, Z});
  a->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.5, -0.5}});
  a->key({.t = 0.001, .dur = 2.0, .ease = "linear", .at = vec3{X + 0.55, WALK_Y, Z}, .walk = 1});
  a->key({.t = SCARE + 0.04, .dur = 0.06, .face = "shock", .pop = 1, .gaze = vec2{0.6, -0.6}});
  a->key({.t = SCARE + 0.09, .dur = 0.18, .ease = "back", .pose = "armsUp", .lean = -4});
  a->key({.t = SCARE + 0.7, .dur = 0.2, .face = "nervous", .sweat = 1, .pose = "brace", .lean = 0});
  a->blink({SCARE + 0.02, SCARE + 0.78});
  a->live(*w);
  w->tick([=](double t, World&) { birds.put(t, SCARE); });
  w->camera = cameraPath({{.t = 0, .p = {X + 2.9, 1.45, Z - 2.8}, .look = vec3{X - 1.45, 1.28, Z}, .fov = 72},
                          {.t = 2.5, .p = {X + 3.4, 1.45, Z - 2.8}, .look = vec3{X + 0.55, 1.28, Z}, .fov = 72, .move = 2.4, .ease = "soft", .creep = 0.05}});
  return w;
}

// ------------------------------------------------------------------ shot 2: the panic, close
std::shared_ptr<World> reactShot() {
  auto w = street(); auto a = person(*w, {X + 0.55, WALK_Y, Z});
  a->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .lean = -4, .gaze = vec2{0.6, -0.7}});
  a->key({.t = 0.18, .dur = 0.08, .pitch = 0.55, .yaw = 0.35, .tilt = 5});
  a->key({.t = 0.3, .dur = 0.1, .face = "terror", .pop = 1, .sweat = 1});
  a->key({.t = 0.55, .dur = 0.16, .ease = "back", .pose = "armsUp", .shake = 1, .lean = 3});
  a->key({.t = 1.2, .dur = 0.2, .face = "nervous", .pitch = 0.35, .gaze = vec2{-0.6, 0.2}, .shake = 0});
  a->key({.t = 1.55, .dur = 0.08, .face = "laugh", .pop = 1, .lean = 0});
  a->key({.t = 1.65, .dur = 0.16, .ease = "back", .pose = "handOnHip"});
  a->key({.t = 1.9, .dur = 0.18, .face = "grin", .pose = "shrug", .gaze = vec2{0, -0.2}});
  a->blink({0.12, 0.66});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {X + 0.65, 1.5, Z - 2.7}, .look = vec3{X + 0.55, 1.2, Z}, .fov = 68, .creep = 0.1}});
  return w;
}
}  // namespace

RK_SCENE(my_film) {
  return joinShots({{"walk", 2.5, walkShot}, {"react", 2.5, reactShot}});
}
