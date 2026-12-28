// Pudding Guy: 1999. A 54.29 second vertical short cut to the supplied Arabic narration.
#include "kit.h"
using namespace rk;

namespace {
using W = std::shared_ptr<World>;

Tex puddingLabel() {
  static Tex t = tex(192, 128, [](Canvas& c) {
    c.fillStyle("#f5d761"); c.fillRect(0,0,192,128);
    c.fillStyle("#4d1f24"); c.fillRect(0,0,192,25);
    c.font("ArchivoBlack-Regular", 22); c.textAlign("center"); c.fillStyle("#fff5dc"); c.fillText("CHOCO",96,19);
    c.font("Anton-Regular", 42); c.fillStyle("#662b26"); c.fillText("PUDDING",96,72);
    c.font("Arimo-Bold", 14); c.fillStyle("#4d1f24"); c.fillText("RICH & CREAMY",96,105);
  });
  return t;
}

N pudding(vec3 p, double s = 1) {
  N g=group();
  g->add(box({.32*s,.40*s,.24*s},p+vec3{0,.20*s,0},surf("#702d31",{.pattern=Pat::Paint})));
  g->add(box({.345*s,.055*s,.255*s},p+vec3{0,.425*s,0},surf("#dfc99a",{.metal=.12})));
  g->add(decal(puddingLabel(),.27*s,.18*s,p+vec3{0,.22*s,.123*s}));
  return g;
}

N carton(vec3 p, double s=1, const std::string& col="#b77942") {
  N g=group(); g->add(box({.72*s,.50*s,.62*s},p+vec3{0,.25*s,0},surf(col,{.pattern=Pat::Siding,.w=.48,.h=.36})));
  g->add(box({.74*s,.05*s,.64*s},p+vec3{0,.525*s,0},surf("#ddbd85")));
  g->add(decal(puddingLabel(),.46*s,.22*s,p+vec3{0,.29*s,.315*s})); return g;
}

void placard(N set, const std::string& words, vec3 at, double width, double height,
             const std::string& board="#f3d54e", const std::string& ink="#18243b") {
  Tex t=tex(512,256,[=](Canvas& c) {
    c.fillStyle(board); c.fillRect(0,0,512,256);
    c.strokeStyle("#171d2d"); c.lineWidth(11); c.strokeRect(5,5,502,246);
    c.font("ArchivoBlack-Regular", words.size()>14?29:words.size()>9?42:66);
    c.textAlign("center"); c.textBaseline("middle"); c.fillStyle(ink); c.fillText(words,256,130);
  });
  set->add(box({width,height,.12},at,surf("#20273a",{.rough=.52})));
  set->add(decal(t,width-.10,height-.10,at+vec3{0,0,.066}));
}

N roomWall(double width, double height, vec3 at, const std::string& upper, const std::string& lower) {
  N g=group();
  g->add(box({width,height,.24},at+vec3{0,height*.5,0},surf(upper,{.pattern=Pat::Siding,.w=.75,.h=.42})));
  g->add(box({width,.95,.27},at+vec3{0,.48,.015},surf(lower,{.pattern=Pat::Planks,.w=.65,.h=.20})));
  g->add(box({width,.16,.32},at+vec3{0,1.02,.015},surf("#e9b55b")));
  return g;
}

std::shared_ptr<Actor> actor(World& w, const std::string& person, vec3 at,
                             const std::string& face, const std::string& pose,
                             double h=1, double base=PI, double yaw=0) {
  auto a=w.keep(std::make_shared<Actor>(person,ActorOpt{.at=at,.base=base,.h=h}));
  w.add(a->node); a->key({.t=0,.dur=0,.face=face,.pose=pose,.yaw=yaw}); a->live(w); return a;
}

N mapBoard() {
  Tex t=tex(512,360,[](Canvas& c) {
    c.fillStyle("#d8e6d3"); c.fillRect(0,0,512,360);
    c.fillStyle("#a6c38c"); c.beginPath(); c.moveTo(25,60); c.lineTo(160,20); c.lineTo(300,85); c.lineTo(470,40); c.lineTo(480,270); c.lineTo(320,335); c.lineTo(170,280); c.lineTo(30,320); c.closePath(); c.fill();
    c.strokeStyle("#fff4c9"); c.lineWidth(13); c.beginPath(); c.moveTo(70,280); c.lineTo(130,220); c.lineTo(205,240); c.lineTo(265,145); c.lineTo(350,150); c.lineTo(435,72); c.stroke();
    c.fillStyle("#e85e4f"); for(auto p:std::vector<vec2>{{70,280},{110,245},{150,225},{205,240},{265,145},{310,146},{350,150},{395,110},{435,72},{460,62}}){c.beginPath();c.arc(p.x,p.y,13,0,2*PI);c.fill();}
    c.font("ArchivoBlack-Regular",34); c.textAlign("center"); c.fillStyle("#18243b"); c.fillText("10 STORES",256,336);
  });
  N g=group();
  g->add(box({4.2,3.0,.14},{0,2.1,-4.8},surf("#7d5535")));
  g->add(decal(t,4.05,2.85,{0,2.1,-4.71})); return g;
}

N planeModel() {
  Shape s;
  s.moveTo(2.15,0).lineTo(1.55,.16).lineTo(.65,.18).lineTo(-1.38,.16)
   .lineTo(-1.78,1.15).lineTo(-2.05,1.15).lineTo(-1.80,.15)
   .lineTo(-2.25,.12).lineTo(-2.55,.42).lineTo(-2.68,.42).lineTo(-2.52,0)
   .lineTo(-2.68,-.48).lineTo(-2.55,-.48).lineTo(-2.25,-.12)
   .lineTo(-1.80,-.15).lineTo(-2.05,-1.15).lineTo(-1.78,-1.15)
   .lineTo(-1.38,-.16).lineTo(.65,-.18).lineTo(1.55,-.16);
  N g=group();
  g->add(mesh(extrudeGeo(s,Extrude{.depth=.14,.bevel=.025}),surf("#e8edf0",{.metal=.12,.rough=.52})));
  for(double x:{-1.05,-.72,-.39,-.06,.27,.60,.93}) g->add(box({.12,.07,.045},{x,.205,.16},surf("#263a52")));
  return g;
}

std::shared_ptr<World> scene(int id) {
  const bool night=(id==19 || id==23 || id==24);
  auto w=std::make_shared<World>(night?"roomNight":"cityDay");
  w->sun(night?vec3{.1,.35,.8}:vec3{.48,.82,-.65});
  breathe(*w,{.place="room",.time=night?"night":"day"});
  if(night) w->lamps={{{0,3,-1},hex("#ffc070"),2.3,9}};
  if(id==24) w->lamps={{{0,4.6,-3.4},hex("#ffc070"),1.8,9}};  // the calendar close-up must not sit in the lamp's face
  Mat tile=surf("#ddd1b8",{.pattern=Pat::Paving,.w=1.0,.h=.75});
  Mat check=surf("#e8e4da",{.pattern=Pat::Paving,.w=.9,.h=.9});
  Mat metal=surf("#41505d",{.pattern=Pat::Metal,.rough=.62});
  Mat rail=surf("#182436");
  N set=group();
  set->add(box({14,.22,14},{0,-.11,-.8},(id==8||id==9||id==12)?check:tile));
  const bool store=(id==0||id==1||id==4||id==5||id==6||id==8||id==9||id==11||id==12||id==13);
  const bool garage=(id==7||id==19||id==23||id==24);
  if(store) {
    set->add(roomWall(14,8,{0,0,-6.2},"#78a16e","#d99a51"));
    set->add(box({14,.18,12},{0,6.95,-.5},surf("#eee5d3")));
    for(double lx:{-4.0,0.0,4.0}) set->add(box({1.7,.08,.28},{lx,6.80,-1.0},surf("#fff0c1",{.emit=.35})));
    // Green upper wall, honey-colored wood wainscot, ceiling lights and framed local signs.
    for(double x:{-4.8,-1.6,1.6,4.8}) {
      set->add(box({.12,8,.15},{x,4,-5.98},surf("#58885d")));
      set->add(box({.045,.22,.07},{x,1.55,-5.80},surf("#a86b35")));
    }
    for(double x:{-4.5,-1.5,1.5,4.5}) {
      set->add(box({2.35,.10,.42},{x,2.25,-5.3},surf("#3d4d59")));
      for(int j=0;j<4;j++) set->add(box({.39,.8,.25},{x-.66+j*.44,2.68,-5.04},surf(j%2?"#59a9d8":"#e54f50")));
    }
    if(id==0||id==1||id==5||id==6||id==8||id==9||id==11||id==12) {
      for(double z:{-4.6,-3.35,-2.1}) {
        if(id==11 && z==-2.1) continue;
        set->add(box({7.8,2.8,.22},{0,1.54,z},metal));
        for(double y:{.48,1.15,1.82,2.49}) set->add(box({7.72,.09,.46},{0,y,z+.13},surf("#e7d8b8")));
        if(id!=6) for(int row=0;row<3;row++) for(int col=0;col<8;col++) set->add(pudding({-3.35+col*.96,.55+row*.68,z+.34},.88));
      }
      placard(set,id==6?"SOLD OUT":"PUDDING SALE",{0,4.35,-5.62},4.0,.76,id==6?"#dd4d47":"#f1cb48");
    }
  } else if(garage) {
    set->add(roomWall(14,9,{0,0,-6.2},night?"#394763":"#b6b7b2",night?"#554331":"#7d583d"));
    set->add(box({14,.18,12},{0,7.35,-.5},surf(night?"#353b4c":"#e8e2d5")));
    for(double lx:{-4.0,0.0,4.0}) set->add(box({1.7,.08,.28},{lx,7.20,-1.0},surf("#fff0c1",{.emit=.28})));
    for(int row=0;row<6;row++) for(int col=0;col<8;col++) set->add(carton({-3.2+col*.92,.12+row*.78,-5.45},1.04));
    placard(set,id==23?"MAY 31":"GARAGE",{0,6.45,-5.56},3.0,.8,"#f1d469");
  } else {
    set->add(roomWall(14,9,{0,0,-6.2},"#79b9d1","#35a8c6"));
    set->add(box({14,.18,12},{0,7.35,-.5},surf("#e8e2d5")));
    for(double lx:{-4.0,0.0,4.0}) set->add(box({1.7,.08,.28},{lx,7.20,-1.0},surf("#fff0c1",{.emit=.28})));
    for(double x:{-5.0,-2.5,0.0,2.5,5.0}) set->add(box({.08,8,.14},{x,4,-5.95},surf("#65a8be")));
  }
  // Story-specific 3D props, signs, counters and focal objects.
  N cart=group(); N garageDoor=nullptr, receipt=nullptr, envelope=nullptr, plane=nullptr, truckNode=nullptr, clockHand=nullptr, ticket=nullptr; std::vector<N> weekPages;
  if(id==0) {
    // Oversized shopping cart packed with branded pudding.
    cart->add(box({2.0,.12,1.15},{0,.8,.45},metal));
    for(double x:{-.95,.95}) for(double y:{.98,1.4,1.82}) cart->add(bar({x,y,.0},{x,y,1.0},.045,rail));
    for(double z:{.05,1.0}) for(double y:{.98,1.38,1.78}) cart->add(bar({-.95,y,z},{.95,y,z},.045,rail));
    for(double x:{-.72,.72}) cart->add(mesh(cylinderGeo(.17,.17,.1,18),rail,{x,.58,.35}));
    for(int col=0;col<4;col++) for(int row=0;row<3;row++) cart->add(pudding({-.72+col*.48,1.0+row*.38,.48},.9));
    cart->pos={.55,0,.5}; cart->dynamic=true; set->add(cart);
    placard(set,"12,000 CUPS",{0,4.5,-5.55},4.2,.92,"#e94843");
  }
  if(id==1) {
    placard(set,"7 DAYS",{2.3,3.8,-5.15},2.4,1.0,"#f0d260");
    for(int d=0;d<7;d++) { N page=box({.45,.65,.045},{1.0+d*.43,2.1,-4.9},surf(d<5?"#fff4d8":"#f1ba5a")); page->dynamic=true; weekPages.push_back(page); set->add(page); }
  }
  if(id==2) {
    set->add(roomWall(14,8,{0,0,-6.2},"#bbd6bf","#a76942"));
    set->add(box({3.4,.15,1.4},{0,.86,-.2},surf("#80563a",{.pattern=Pat::Planks,.w=1,.h=.22})));
    set->add(pudding({0,.94,-.1},1.65)); set->add(mesh(cylinderGeo(.28,.28,.05,30),surf("#e8e7df"),{-1.15,1.0,-.1}));
    placard(set,"NO TASTE",{2.7,3.8,-5.5},2.1,.7,"#df594a");
  }
  if(id==3) {
    set->add(box({14,.24,10},{0,-.12,-.4},surf("#66696a",{.pattern=Pat::Asphalt,.w=2,.h=2})));
    set->add(box({14,5,.22},{0,2.5,-5.5},surf("#e2a853",{.pattern=Pat::Brick,.w=1.1,.h=.6})));
    placard(set,"CALIFORNIA 1999",{0,3.2,-5.32},5.6,1.1,"#f5dc8e");
    for(int i=0;i<5;i++) set->add(box({.12,2.0,.12},{-5+i*2.5,1,-4.8},surf("#44515a")));
  }
  if(id==4) set->add(mapBoard());
  if(id==5) {
    // Filled aisle and six product packs flying from shelf into a rolling wire cart.
    for(int i=0;i<6;i++) {N b=pudding({-2.7+i*.62,1.7,-2.0},.9); b->dynamic=true; set->add(b);}
    cart->add(box({1.7,.1,1.0},{0,.7,0},metal)); cart->pos={-2,0,1}; cart->dynamic=true; set->add(cart);
  }
  if(id==6) {
    N weed=group(); weed->add(mesh(sphereGeo(.26,12,8),surf("#a78954"),{0,.4,-1}));
    for(int i=0;i<7;i++) weed->add(bar({0,.4,-1},{.45*std::cos(i*PI/3.5),.4+.38*std::sin(i*PI/3.5),-1},.025,surf("#72583b")));
    weed->dynamic=true; set->add(weed);
  }
  if(id==7) {
    garageDoor=box({8,3.4,.16},{0,1.72,-3.96},surf("#b9b6ab",{.pattern=Pat::Metal,.w=1,.h=.32})); garageDoor->dynamic=true; set->add(garageDoor);
    placard(set,"12,000 PUDDINGS",{0,7.35,-5.55},4.6,.8,"#e9bd58");
  }
  if(id==8||id==9) {
    set->add(box({5.2,1.05,1.0},{0,.55,-.15},surf("#4b5964")));
    set->add(box({5.3,.12,1.08},{0,1.12,-.15},surf("#e1d3bb")));
    set->add(box({.9,.45,.65},{-1.6,1.4,-.3},surf("#161e2a")));
    for(int i=0;i<8;i++) {N r=box({.1,.08,.03},{1.8,1.2-i*.19,-.1},surf("#fff8dd")); r->dynamic=true; set->add(r);}
    placard(set,"CHECKOUT 4",{0,4.2,-5.52},3.2,.74,"#f2d45a");
  }
  if(id==10||id==14||id==15) {
    // Separate close-up insert, cinematic dark surround and giant readable money label.
    set->add(box({6,6,.2},{0,3,-5.8},surf(id==14?"#3d4656":"#80b7cc")));
    if(id==15) {
      placard(set,"$3,140",{0,3.8,-5.55},4.1,1.35,"#e8d75c");
      for(int i=0;i<8;i++) set->add(box({.72,.34,.04},{-2.6+i*.74,1.55+i%2*.25,-4.8},surf(i%2?"#7ba971":"#8ab27a")));
    }
  }
  if(id==11) {
    set->add(box({1.35,1.15,.42},{-.25,1.38,-2.55},surf("#292f3e")));
    set->add(box({1.16,.83,.08},{-.25,1.45,-2.3},surf("#b63838",{.emit=.2})));
    placard(set,"Y2K 2000",{0,4.1,-5.52},3.8,.94,"#ce453c");
  }
  if(id==12) {
    placard(set,"PUDDING GUY",{0,4.0,-5.55},4.4,.94,"#eecb50");
    set->add(box({5,.18,.5},{0,.1,-.5},surf("#82613e")));
  }
  if(id==13) {
    placard(set,"PUDDING GUY",{0,4.0,-5.5},5.1,1.25,"#eecb50");
    for(int i=0;i<4;i++) set->add(carton({-2.2+i*1.35,.15,-2.8},.9));
  }
  if(id==16) {
    set->add(roomWall(14,8,{0,0,-6.2},"#bbd6bf","#9c6947"));
    set->add(box({4.0,.16,2.0},{0,.72,-.3},surf("#80563a",{.pattern=Pat::Planks,.w=1.3,.h=.2})));
    set->add(pudding({0,.82,-.15},2.35));
    placard(set,"25 CENTS",{2.5,2.4,-2.8},2.1,.78,"#f1d55d");
  }
  if(id==17) {
    set->add(box({5.2,3.0,.22},{0,3.0,-5.4},surf("#e4b954")));
    placard(set,"BUY PUDDING / FLY FREE",{0,3.2,-5.22},4.8,2.2,"#4e8db7","#fff2b0");
    N p=group(); p->add(planeModel()); p->pos={-2.7,3.7,-4.3}; p->dynamic=true; plane=p; set->add(plane);
  }
  if(id==18) {
    set->add(box({3.4,.16,2.4},{0,.78,-.2},surf("#80563a",{.pattern=Pat::Planks,.w=1,.h=.2})));
    envelope=box({1.1,.12,.9},{0.1,.98,-.3},surf("#f3eddb")); envelope->dynamic=true; set->add(envelope);
    for(int i=0;i<10;i++) {N bar=box({.045,.25,.035},{-0.7+i*.115,1.4,-.1},surf("#101522")); bar->dynamic=true; set->add(bar);}
    placard(set,"10 BARCODES",{0,4,-5.52},3.5,.82,"#f1d35b");
  }
  if(id==19) {
    set->add(box({3.4,.16,2.0},{0,.8,-.25},surf("#80563a",{.pattern=Pat::Planks,.w=1,.h=.2})));
    placard(set,"1,000 MILES",{0,3.0,-3.6},2.8,.95,"#e8c34d","#27324a");
    placard(set,"MAY FLIGHT OFFER",{0,4.4,-5.55},3.9,.85,"#f5e4ad");
    // The boarding-pass card sits on the table so the rising ticket never covers its words.
    ticket=box({2.25,.12,1.15},{0,1.25,-.2},surf("#e8c34d")); ticket->dynamic=true; set->add(ticket); placard(set,"BOARDING PASS",{0,1.08,-1.05},1.2,.4,"#e9ca65");
  }
  if(id==20||id==21) {
    set->add(box({4.2,.14,1.8},{0,.72,-.25},surf("#815b3d",{.pattern=Pat::Planks,.w=1,.h=.2})));
    if(id==20) {
      // The balance, compact enough to stay inside the close framing: quarter on the left pan,
      // pudding cup on the right, sign sized to the shot.
      set->add(mesh(cylinderGeo(.20,.20,.07,28),surf("#dbb54b",{.metal=.4}),{-.36,.86,-.1}));
      set->add(mesh(cylinderGeo(.085,.085,.035,18),surf("#e8c34d",{.metal=.55}),{-.36,.915,-.1}));
      set->add(bar({-.46,1.48,-.1},{.46,1.48,-.1},.06,surf("#465365")));
      set->add(bar({0,1.02,-.1},{0,1.47,-.1},.09,surf("#9b7049")));
      set->add(bar({-.42,1.46,-.1},{-.36,.92,-.1},.03,surf("#465365")));
      set->add(bar({.42,1.46,-.1},{.36,.92,-.1},.03,surf("#465365")));
      set->add(mesh(cylinderGeo(.18,.18,.06,24),surf("#dbb54b",{.metal=.4}),{.36,.90,-.1}));
      set->add(pudding({.36,.93,-.1},.55));
      placard(set,"$0.25 = 1,000 MI",{0,3.9,-5.55},3.6,.85,"#f3d458");
    } else {
      for(int i=0;i<10;i++) set->add(pudding({-2.0+i*.44,.82,-.1},.83));
      placard(set,"10 FOR $2.50",{0,3.0,-5.55},4.5,.95,"#f1d14d");
    }
  }
  if(id==22) {
    placard(set,"1,000 MILES",{0,4.1,-5.55},4.2,1.0,"#e9d45b");
    N p=group(); p->add(planeModel()); p->pos={-2.7,3.0,-2.5}; p->dynamic=true; plane=p; set->add(plane);
  }
  if(id==23) {
    // Giant wall clock, fully inside the frame: dark rim, cream face, red hand sweeping fast.
    set->add(mesh(cylinderGeo(.62,.62,.05,28),surf("#2b3442"),{1.5,3.0,-4.34},quat::axis({1,0,0},PI/2)));
    set->add(mesh(cylinderGeo(.55,.55,.06,28),surf("#f4efe2"),{1.5,3.0,-4.30},quat::axis({1,0,0},PI/2)));
    set->add(bar({1.5,3.0,-4.24},{1.5,3.22,-4.24},.030,surf("#2b3442")));
    N hand=group(); hand->pos={1.5,3.0,-4.20};
    hand->add(bar({0,0,0},{0,.46,0},.045,surf("#b5312d")));
    clockHand=hand; clockHand->dynamic=true; set->add(clockHand);
    placard(set,"MAY 31",{-0.6,3.1,-4.1},2.0,1.0,"#e55048");
    // The story's small scissors: the hand closes on the red ring handles, blades hang down and
    // outward, away from the body.
    N sc=group();
    sc->add(mesh(cylinderGeo(.040,.040,.016,14),surf("#b5312d"),{-.042,0,0}));
    sc->add(mesh(cylinderGeo(.040,.040,.016,14),surf("#b5312d"),{ .042,0,0}));
    sc->add(bar({-.030,-.030,0},{.215,-.295,0},.012,surf("#d9dce0",{.metal=.65,.rough=.25})));
    sc->add(bar({ .030,-.030,0},{.155,-.335,0},.012,surf("#d9dce0",{.metal=.65,.rough=.25})));
    sc->add(box({.045,.045,.028},{.012,-.115,0},surf("#3a4149",{.metal=.5})));
    sc->pos={-.24,.86,-1.02}; sc->dynamic=true; set->add(sc);
  }
  if(id==24) {
    // Close-up insert: the May calendar, its last pages flying toward the red 31.
    Tex cal=tex(512,640,[](Canvas& c){
      c.fillStyle("#f7f2e3"); c.fillRect(0,0,512,640);
      c.fillStyle("#c8453a"); c.fillRect(0,0,512,108);
      c.font("ArchivoBlack-Regular",70); c.textAlign("center"); c.fillStyle("#fff5dc"); c.fillText("MAY",256,82);
      c.strokeStyle("#c9c2ae"); c.lineWidth(3);
      for(int r=0;r<5;r++) for(int col=0;col<7;col++) c.strokeRect(20+col*68,128+r*98,64,92);
      c.font("Arimo-Bold",28); c.fillStyle("#8d8778");
      int d=1; for(int r=0;r<5;r++) for(int col=0;col<7;col++) { if(d<31) c.fillText(std::to_string(d),52+col*68,182+r*98); ++d; }
      c.font("Anton-Regular",56); c.fillStyle("#c8453a"); c.fillText("31",52+6*68,196+4*98);
    });
    set->add(box({1.55,1.95,.10},{0,2.15,-1.6},surf("#8a6a45")));
    set->add(decal(cal,1.42,1.80,{0,2.15,-1.545}));
    for(int i=0;i<4;i++){ N page=box({.38,.46,.03},{.05+i*.08,2.85-i*.05,-1.44},surf(i%2?"#fff8e8":"#fdeedd")); page->dynamic=true; weekPages.push_back(page); set->add(page); }
  }
  if(id==25) {
    set->add(roomWall(14,8,{0,0,-6.2},"#a4c29f","#a06b44"));
    N van=group();
    van->add(box({3.7,1.05,1.5},{0,.95,0},surf("#e3513b")));
    van->add(box({1.2,.95,1.45},{-1.08,1.82,0},surf("#cce2e5")));
    van->add(box({.9,.55,.06},{-1.1,1.84,.76},surf("#8ac3dc")));
    for(double x:{-1.1,1.2}) van->add(mesh(cylinderGeo(.32,.32,.18,20),surf("#252b33"),{x,.38,.72},quat::axis({1,0,0},PI/2)));
    for(int i=0;i<4;i++) van->add(carton({-.35+i*.68,1.55,0},.78));
    van->pos={-3.4,0,-2.5}; van->dynamic=true; truckNode=van; set->add(van);
    placard(set,"COMMUNITY FOOD BANK",{0,4.2,-5.5},5.3,.9,"#efd26a");
  }
  if(id==26) {
    set->add(box({5.5,.85,1.4},{0,.48,-.45},surf("#986c4c")));
    set->add(box({5.6,.12,1.45},{0,.96,-.45},surf("#f0e2c6")));
    for(int i=0;i<6;i++) set->add(carton({-2.3+i*.9,1.1,-.4},.8));
    placard(set,"FOOD BANK",{0,4,-5.55},3.8,.85,"#e9d65d");
  }
  if(id==27) {
    for(double x:{-4.8,-2.4,2.4,4.8}) {set->add(box({.22,5.4,.28},{x,2.7,-4.95},surf("#e9edf0"))); set->add(box({1.8,2.1,.10},{x,3.0,-5.1},surf("#84bdd4",{.metal=.14})));}
    set->add(box({13,.20,.45},{0,6.1,-5.0},surf("#f1e7cf")));
    placard(set,"GATE 12   DEPARTURES",{0,5.1,-5.35},5.6,.7,"#324b61","#f0d95c");
    placard(set,"1,253,000 MILES",{0,4.2,-5.55},5.5,1.05,"#2f6d9d","#f3e077");
    for(int i=0;i<5;i++) set->add(box({.55,1.2,.12},{-2.5+i*1.25,2.2,-5.35},surf(i%2?"#5ba9d0":"#e6e2d9")));
    set->add(box({1.0,.65,.65},{1.8,.36,-.4},surf("#4c6071")));
  }
  if(id==28) {
    set->add(box({14,9,.18},{0,4.5,-6},surf("#70acd3")));
    placard(set,"TAX DEDUCTION $815",{0,4.2,-5.55},4.0,.95,"#f4e3b2");
    N p=group(); p->add(planeModel()); p->pos={-2.5,3.0,-3.2}; p->dynamic=true; plane=p; set->add(plane);
    // The official receipt drifts down beside the climbing plane: paper, grey text lines, red stamp.
    N rec=group();
    rec->add(box({.78,1.05,.05},{0,0,0},surf("#f7f3e6")));
    rec->add(box({.52,.05,.055},{-.06,.34,0},surf("#8d8778")));
    rec->add(box({.52,.05,.055},{-.06,.22,0},surf("#8d8778")));
    rec->add(box({.52,.05,.055},{-.06,.10,0},surf("#8d8778")));
    rec->add(box({.34,.34,.06},{.14,-.28,0},surf("#c8453a",{.emit=.2})));
    rec->pos={1.35,5.4,-4.5}; rec->dynamic=true; receipt=rec; set->add(rec);
  }
  // Lift the garage door, sweep products into the cart, spill receipt, fly the plane and roll the donation van.
  w->add(bake(set));
  if(id==1) w->tick([=](double t,World&) { for(size_t i=0;i<weekPages.size();++i) { double k=smoothstep(.15+i*.13,.55+i*.13,t); weekPages[i]->pos.y=2.1+2.7*k; weekPages[i]->rot=quat::axis({0,0,1},-.25*k); } });
  if(id==5) w->tick([=](double t,World&) {
    double k=smoothstep(.15,1.35,t);
    cart->pos={-2+2.25*k,0,1-.2*k};
    int n=0; for(auto& child:set->kids) if(child->dynamic && child!=cart) { child->pos={-2.7+(n%6)*.62+2.2*k,1.7-.85*k,-2.0+1.5*k}; ++n; }
  });
  if(id==7) w->tick([=](double t,World&) { garageDoor->pos.y=1.75+3.35*smoothstep(.1,1.45,t); });
  if(id==6) w->tick([=](double t,World&) { if(!set->kids.empty()) {auto weed=set->kids.back(); weed->pos.x=-3.0+1.7*t; weed->rot=quat::axis({0,0,1},t*2.8);} });
  if(id==8||id==9) w->tick([=](double t,World&) { int i=0; for(auto& child:set->kids) if(child->dynamic) {child->pos.y=1.2-i*.19-.55*smoothstep(.15,.95,t); ++i;} });
  if(id==18) w->tick([=](double t,World&) { int i=0; for(auto& child:set->kids) if(child->dynamic) { if(child==envelope) child->pos.x=0.1-.06*smoothstep(.4,1.55,t); else { double x0=-0.7+(i%10)*.115; child->pos.x=x0+(0.1-x0)*smoothstep(.2,1.25,t); child->pos.y=1.4-.42*smoothstep(.2,1.25,t); ++i; } } });
  if(id==17||id==22||id==28) w->tick([=](double t,World&) { if(plane) {plane->pos.x=(id==28?-2.5:-2.7)+smoothstep(.0,id==28?1.5:2.0,t)*(id==28?3.0:5.4); plane->pos.y=(id==28?2.3:2.8)+.3*std::sin(t*3); plane->rot=quat::axis({0,1,0},-.06); } });
  if(id==28) w->tick([=](double t,World&) { if(receipt) receipt->pos.y=5.4-2.3*smoothstep(.05,1.7,t); });
  if(id==19) w->tick([=](double t,World&) { if(ticket) {ticket->pos.y=1.25+1.0*smoothstep(.2,1.1,t); ticket->rot=quat::axis({0,0,1},.15*(1-smoothstep(.2,1.2,t)));} });
  if(id==23) w->tick([=](double t,World&) { clockHand->rot=quat::axis({0,0,1},-t*3.2); });
  if(id==24) w->tick([=](double t,World&) { for(size_t i=0;i<weekPages.size();++i) { double k=smoothstep(.06+i*.11,.62+i*.11,t); auto L=[&](double a,double b){ return a+(b-a)*k; }; weekPages[i]->pos=vec3{L(.05+i*.08,.18+.05*i), L(2.85-i*.05,1.66+.06*i), L(-1.44,-1.48)}; weekPages[i]->rot=quat::axis({0,0,1},-.5*k-.15*i*k); } });
  if(id==25) w->tick([=](double t,World&) { truckNode->pos.x=-3.4+2.4*smoothstep(.1,1.9,t); });
  auto david=actor(*w,"max",{id==0?-.35:-.5,WALK_Y,id==0?1.55:-1.15},"deadpan","relaxed",1.0,id==0?0:PI);
  if(id==0) david->key({.t=.05,.dur=1.5,.ease="linear",.at=vec3{.25,WALK_Y,1.55},.walk=1});
  if(id==5||id==25) david->key({.t=.05,.dur=1.5,.ease="linear",.at=vec3{.75,WALK_Y,-1.15},.walk=1});
  if(id==0) david->key({.t=.3,.dur=.2,.face="smug",.pose="strut"});
  if(id==2) david->key({.t=.0,.dur=0,.face="stern",.pose="point"});
  if(id==8) david->key({.t=.1,.dur=.2,.face="surprised",.pose="think"});
  if(id==9) david->key({.t=.1,.dur=.2,.face="talk",.pose="point",.talk="calm"});
  if(id==10) david->key({.t=.0,.dur=0,.face="deadpan",.pose="relaxed",.yaw=.08});
  if(id==11) david->key({.t=.1,.dur=.2,.face="smug",.pose="think"});
  if(id==13) david->key({.t=.1,.dur=.2,.face="grin",.pose="strut"});
  if(id==14) david->key({.t=0,.dur=0,.face="surprised",.pose="armsUp"});
  if(id==15) david->key({.t=.1,.dur=.2,.face="suspicious",.pose="think"});
  if(id==19) david->key({.t=.2,.dur=.2,.face="tired",.pose="slump",.sweat=.6});
  if(id==23) david->key({.t=.2,.dur=.2,.face="tired",.pose="slump",.sweat=.6,.gripR=vec3{-.24,.86,-1.02}});
  if(id==21||id==25||id==26||id==27||id==28) david->key({.t=.1,.dur=.2,.face="happy",.pose="strut"});
  if(id==22) david->key({.t=.1,.dur=.2,.face="grin",.pose="wave"});
  if(id==0||id==5) david->blink({.8});
  if(id==1||id==4||id==6||id==16||id==18||id==19||id==20||id==21||id==24||id==28) david->node->visible=false;
  // Counter staff, laughing supermarket crew, charity volunteers.
  if(id==8||id==9) actor(*w,"gus",{1.35,WALK_Y,-2.05},id==8?"surprised":"talk",id==8?"think":"point",.95,PI);
  if(id==12) { actor(*w,"gus",{-2.0,WALK_Y,-1.5},"laugh","shrug",.9,PI); actor(*w,"ivy",{1.1,WALK_Y,-1.55},"laugh","handOnHip",.9,PI); actor(*w,"leo",{2.7,WALK_Y,-1.3},"laugh","shrug",.88,PI); }
  if(id==26) { actor(*w,"ivy",{-1.45,WALK_Y,-1.45},"happy","holdPhone",.92,PI); actor(*w,"gus",{1.1,WALK_Y,-1.6},"happy","point",.95,PI); actor(*w,"leo",{1.6,WALK_Y,-1.5},"happy","relaxed",.9,PI); }
  w->nearShadow={{0,.5,-1},8}; w->farShadow.at={0,0,-3};
  // Shot-specific framing: a close character, then a different axis and scale on every beat.
  double cameraZ=1.95, cameraX=-.2, cameraY=1.42, lookY=1.3, fov=62;
  if(id==0) {cameraZ=4.05; fov=68;}
  if(id==4) {cameraZ=3.55; fov=65;}
  if(id==7) {cameraZ=3.75; fov=66;}
  if(id==12||id==26) {cameraZ=3.45; fov=66;}
  if(id==25||id==27) {cameraZ=3.75; fov=67;}
  if(id==10||id==14) {cameraZ=1.15; cameraX=-.5; cameraY=1.55; lookY=1.48; fov=50;}
  if(id==16||id==18||id==20||id==21) {cameraZ=2.10; cameraY=1.25; lookY=1.0; fov=48;}
  if(id==15) {
    w->camera=[=](double t,Camera& c){ double a=-.35+t*.25; c.pos={3.0*std::sin(a),1.5,-1.2+3.0*std::cos(a)}; c.lookAt({0,1.25,-1.2}); c.fov=58; };
  } else if(id==1) {
    w->camera=[](double t,Camera& c){ c.pos={2.2,2.6,1.4}; c.lookAt({2.35,2.1,-4.6}); c.fov=54; };
  } else if(id==4) {
    w->camera=[](double t,Camera& c){ c.pos={0,3.4,2.1}; c.lookAt({0,2.2,-4.8}); c.fov=52; };
  } else if(id==6) {
    w->camera=[](double t,Camera& c){ c.pos={0,1.4,1.8}; c.lookAt({0,1.5,-3.1}); c.fov=54; };
  } else if(id==19) {
    w->camera=[](double t,Camera& c){ c.pos={0,2.0,1.65}; c.lookAt({0,1.9,-1.2}); c.fov=53; };
  } else if(id==24) {
    w->camera=[=](double t,Camera& c){ double k=smoothstep(0.,.7,t); c.pos={0,2.05,1.5-1.05*k}; c.lookAt({.28,1.80,-1.55}); c.fov=52-3*k; };  // the zoom lands on the red 31
  } else if(id==0) {
    w->camera=[](double t,Camera& c){ c.pos={-.15,1.42,4.05}; c.lookAt({-.15,1.3,-1.1}); c.fov=68; };
  } else if(id==10||id==14) {
    w->camera=[=](double t,Camera& c){ c.pos={-.5,1.55,1.15}; c.lookAt({-.5,1.48,-1.15}); c.fov=50; };
  } else if(id==16||id==18||id==20||id==21) {
    w->camera=[=](double t,Camera& c){ c.pos={cameraX+.16*std::sin(t*1.5),cameraY,cameraZ}; c.lookAt({0,lookY,-.25}); c.fov=fov; };
  } else if(id==28) {
    w->camera=[](double t,Camera& c){ c.pos={0,3.55,1.6}; c.lookAt({0,3.15,-3.2}); c.fov=54; };
  } else {
    w->camera=cameraPath({{.t=0,.p={cameraX,cameraY,cameraZ},.look=vec3{0,lookY,-1.1},.fov=fov,.creep=(id==0||id==7||id==10||id==23)?0.18:0.06}});
  }
  return w;
}
}  // namespace

RK_SCENE(pudding_guy) {
  using Maker = std::function<std::shared_ptr<World>()>;
  std::vector<Shot> shots;
  const double end[] = {2.04,3.58,4.94,7.06,8.78,10.44,11.86,13.70,15.60,16.96,18.30,20.48,21.82,23.32,24.54,26.80,28.50,30.12,32.26,34.00,36.24,38.76,41.42,43.22,44.92,47.10,50.00,52.40,54.29};
  const char* names[] = {"cart_full","week","refusal","california","ten_stores","sweep","empty_shelf","garage","cashier","question","answer","y2k","laughing_staff","nickname","wait","cost","single_cup","airline_offer","barcodes","free_miles","quarter_math","ten_cups","value","deadline_scissors","deadline_calendar","donation_drive","charity_work","airport","takeoff"};
  double start=0;
  for(int i=0;i<29;i++) { double duration=end[i]-start; int variant=i; shots.push_back({names[i],duration,[variant]{return scene(variant);}}); start=end[i]; }
  Film f=joinShots(std::move(shots)); f.to=54.29; return f;
}
