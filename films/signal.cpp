
// The Parkes radio telescope mystery signal.
#include "kit.h"
using namespace rk;

namespace {
const char* const SCI1 = "gus";
const char* const SCI2 = "max";
const char* const HUNGRY = "leo";

// Desert set: ground + simple telescope towers
N desertSet() {
  N root = group();
  Mat sand = surf("#c4713a", {.pattern = Pat::Dirt});
  Mat metal = surf("#8a8e94");
  root->add(box({200, 0.3, 200}, {0, -0.15, 0}, sand));
  root->add(box({2, 2, 2}, {0, 1, 0}, metal));
  root->add(box({2, 4, 2}, {0, 2, 0}, metal));
  return bake(root);
}

// Kitchen set: floor, walls, microwave box
N kitchenSet() {
  N root = group();
  Mat floor = surf("#6a6a6a", {.pattern = Pat::Paving});
  Mat wall = surf("#d4cfc4");
  Mat micro = surf("#2a2a2a");
  root->add(box({10, 0.1, 10}, {0, -0.05, 0}, floor));
  root->add(box({10, 3, 0.2}, {0, 1.5, -5}, wall));
  root->add(box({10, 3, 0.2}, {-5, 1.5, 0}, wall));
  root->add(box({0.4, 0.3, 0.4}, {0, 1.175, -4.4}, micro));
  return bake(root);
}

std::shared_ptr<World> desertWorld() {
  auto w = std::make_shared<World>("golden");
  w->sun({0.7, 0.4, 0.5});
  breathe(*w, {.place = "desert", .time = "day"});
  w->add(desertSet());
  return w;
}

std::shared_ptr<World> kitchenWorld() {
  auto w = std::make_shared<World>("office");
  breathe(*w, {.place = "room"});
  w->add(kitchenSet());
  return w;
}

std::shared_ptr<Actor> mkActor(World& w, const char* who, vec3 at, double base) {
  auto a = w.keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = base}));
  w.add(a->node);
  return a;
}

std::shared_ptr<World> signalShot() {
  auto w = desertWorld();
  auto g = mkActor(*w, SCI1, {1, 0.15, 1}, PI);
  g->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed"});
  g->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {8, 5, 6}, .look = vec3{0, 2, 0}, .fov = 55}});
  return w;
}
std::shared_ptr<World> ausShot() { auto w = desertWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, 1}, PI); g->key({.t = 0, .dur = 0, .face = "confused", .pose = "think"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {-6, 2, 5}, .look = vec3{0, 2, 0}, .fov = 60}}); return w; }
std::shared_ptr<World> confusedShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "confused", .pose = "think"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0, 1.5, -1}, .look = vec3{0, 1.2, -3}, .fov = 65}}); return w; }
std::shared_ptr<World> listenShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {2, 6, 2}, .look = vec3{0, 4, 0}, .fov = 50}}); return w; }
std::shared_ptr<World> whisperShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {2, 8, 1}, .look = vec3{0, 4, 0}, .fov = 45}}); return w; }
std::shared_ptr<World> blinkShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> rareShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "nervous", .pose = "shrug"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {-0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> slapShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "angry", .pose = "hipsHands"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0, 1.5, -0.5}, .look = vec3{0, 1.2, -3}, .fov = 70}}); return w; }
std::shared_ptr<World> lightningShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "stern", .pose = "point"}); g->key({.t = 1.0, .dur = 0.15, .face = "confused", .pose = "slump"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{0, 1.2, -3}, .fov = 68, .creep = 0.1}}); return w; }
std::shared_ptr<World> focusShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "spot", .pose = "think", .pitch = -0.2}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1.5}, .look = vec3{1, 1.2, -3}, .fov = 66, .creep = 0.15}}); return w; }
std::shared_ptr<World> nearShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "surprised", .pose = "seesIt", .gaze = vec2{0, 0.5}}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {-0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> closeShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .pop = 1}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1.5}, .look = vec3{1, 1.2, -3}, .fov = 66, .creep = 0.2}}); return w; }
std::shared_ptr<World> devicesShot() { auto w = desertWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, 1}, PI); g->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {2, 2, 1}, .look = vec3{0, 1.5, 0}, .fov = 55}}); return w; }
std::shared_ptr<World> freqShot() { auto w = desertWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, 1}, PI); g->key({.t = 0, .dur = 0, .face = "spot", .pose = "point"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {-1, 2, 1}, .look = vec3{0, 1.5, 0}, .fov = 55}}); return w; }
std::shared_ptr<World> microShot() { auto w = desertWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, 1}, PI); g->key({.t = 0, .dur = 0, .face = "surprised", .pose = "seesIt"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {1, 2, 0.5}, .look = vec3{0, 1.5, 0}, .fov = 55}}); return w; }
std::shared_ptr<World> runShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "panic", .pose = "strut"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> heatShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "stern", .pose = "handOnHip"}); g->key({.t = 1.0, .dur = 0.15, .face = "confused", .pose = "shrug"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1.5}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.1}}); return w; }
std::shared_ptr<World> againShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {2, 6, 0}, .look = vec3{0, 4, 0}, .fov = 50}}); return w; }
std::shared_ptr<World> innocentShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "relieved", .pose = "slump"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> habitShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1.5}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.2}}); return w; }
std::shared_ptr<World> openShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1.5}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.2}}); return w; }
std::shared_ptr<World> screamShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {1, 4, 1}, .look = vec3{0, 4, 0}, .fov = 50}}); return w; }
std::shared_ptr<World> culpritShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> rushShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.2}}); return w; }
std::shared_ptr<World> waveShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {1, 4, 0.5}, .look = vec3{0, 4, 0}, .fov = 50}}); return w; }
std::shared_ptr<World> thinkShot() { auto w = desertWorld(); w->camera = cameraPath({{.t = 0, .p = {1, 6, 1}, .look = vec3{0, 4, 0}, .fov = 50}}); return w; }
std::shared_ptr<World> yearsShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "tired", .pose = "slump"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68}}); return w; }
std::shared_ptr<World> reasonShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.2}}); return w; }
std::shared_ptr<World> lunchShot() { auto w = kitchenWorld(); auto g = mkActor(*w, HUNGRY, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"}); g->key({.t = 1.0, .dur = 0.1, .face = "grin", .pop = 0.5}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, -1}, .look = vec3{1, 1.2, -3}, .fov = 68, .creep = 0.2}}); return w; }
std::shared_ptr<World> shoutShot() { auto w = kitchenWorld(); auto g = mkActor(*w, SCI1, {1, 0.15, -3}, PI); g->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .pop = 1}); g->key({.t = 0.5, .dur = 0.15, .face = "angry", .talk = "shout"}); g->live(*w); w->camera = cameraPath({{.t = 0, .p = {0, 1.5, -0.5}, .look = vec3{0, 1.2, -3}, .fov = 70, .creep = 0.2}}); return w; }
}  // namespace

RK_SCENE(signal) {
  Film f = joinShots({
    {"signal", 2.0, signalShot}, {"aus", 1.8, ausShot}, {"confused", 2.3, confusedShot},
    {"listen", 2.0, listenShot}, {"whisper", 1.9, whisperShot}, {"blink", 2.5, blinkShot},
    {"rare", 2.4, rareShot}, {"slap", 2.0, slapShot}, {"lightning", 2.5, lightningShot},
    {"focus", 2.0, focusShot}, {"near", 2.0, nearShot}, {"close", 2.3, closeShot},
    {"devices", 2.0, devicesShot}, {"freq", 2.0, freqShot}, {"micro", 2.3, microShot},
    {"run", 1.8, runShot}, {"heat", 2.0, heatShot}, {"again", 2.5, againShot},
    {"innocent", 2.0, innocentShot}, {"habit", 2.6, habitShot}, {"open", 2.0, openShot},
    {"scream", 3.0, screamShot}, {"culprit", 2.0, culpritShot}, {"rush", 2.0, rushShot},
    {"wave", 2.9, waveShot}, {"think", 2.5, thinkShot}, {"years", 2.8, yearsShot},
    {"reason", 2.1, reasonShot}, {"lunch", 1.6, lunchShot}, {"shout", 1.7, shoutShot}
  });
  return f;
}
