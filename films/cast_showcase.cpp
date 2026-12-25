// Cast showcase: ten people from the cast library meet on a city street, wave, and turn their heads.
// Runs about 4 seconds, no story: a quick check that hats, glasses, beards, skirts and props all render.
#include "kit.h"
using namespace rk;

namespace {
std::shared_ptr<World> castLine() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look; L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"}; L.clouds = 0.35;
  w->add(cityStreet());
  auto person = [&](const char* who, vec3 at, const char* pose = "relaxed", double yaw = 0) {
    auto a = w->keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = yaw})); w->add(a->node);
    a->key({.t = 0, .dur = 0, .face = "cheerful", .pose = pose});
    return a;
  };
  auto pilot = person("c01_pilot_captain", {-2.1, 0, -1.8});
  auto steward = person("c03_flight_attendant", {-1.05, 0, -1.9});
  auto baker = person("c63_baker_master", {0.0, 0, -1.8}, "point");
  auto pirate = person("c76_pirate_captain", {1.05, 0, -1.9});
  auto climber = person("c94_mountaineer", {2.1, 0, -1.8});
  auto nurse = person("c14_nurse_head", {-1.6, 0, 0.5});
  auto robber = person("c41_bank_robber", {-0.53, 0, 0.6});
  auto kid = person("c88_kid_girl_pigtails", {0.53, 0, 0.5});
  auto walker_ = person("c100_commuter_man", {3.1, 0, 1.9});
  pilot->key({.t = 0.1, .dur = 0.35, .face = "grin", .pose = "wave"});
  nurse->key({.t = 0.2, .dur = 0.35, .face = "happy", .pose = "wave"});
  pirate->key({.t = 0.3, .dur = 0.4, .face = "laugh", .pose = "hipsHands"});
  kid->key({.t = 0.35, .dur = 0.35, .face = "grin", .pose = "armsUp"});
  walker_->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "stand"});
  walker_->key({.t = 0.2, .dur = 1.7, .ease = "soft", .at = vec3{1.6, 0, 0.7}, .walk = 1});
  walker_->key({.t = 1.95, .dur = 0.3, .face = "happy", .pose = "wave"});
  for (auto* a : {pilot.get(), steward.get(), baker.get(), pirate.get(), climber.get(), nurse.get(), robber.get(), kid.get(), walker_.get()}) a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.3, 10.6}, .look = vec3{0.0, 1.0, -0.5}, .fov = 44},
                          {.t = 2.4, .p = {0.0, 1.25, 9.8}, .look = vec3{0.0, 1.0, -0.5}, .fov = 42}});
  return w;
}

std::shared_ptr<World> closeTurn() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look; L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"}; L.clouds = 0.3;
  w->add(cityStreet());
  const char* who[] = {"c06_ship_captain", "c14_nurse_head", "c33_chemist_woman", "c76_pirate_captain", "c82_grandma_scarf"};
  for (int i = 0; i < 5; i++) {
    auto a = w->keep(std::make_shared<Actor>(who[i], ActorOpt{.at = {(i - 2) * 0.95, 0, 0.0}, .base = 0})); w->add(a->node);
    a->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed"});
    a->key({.t = 0.15, .dur = 0.4, .ease = "back", .face = "happy", .pose = "wave"});
    a->key({.t = 0.55, .dur = 0.45, .ease = "soft", .yaw = (i % 2 ? 0.8 : -0.8)});
    a->live(*w);
  }
  w->camera = cameraPath({{.t = 0, .p = {0, 1.25, 10.0}, .look = vec3{0, 1.0, 0}, .fov = 46}});
  return w;
}
}
RK_SCENE(cast_showcase) { return joinShots({{"line", 2.4, castLine}, {"turn", 1.4, closeTurn}}); }
