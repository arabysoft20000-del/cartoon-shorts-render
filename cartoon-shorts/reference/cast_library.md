# The 100-character cast library

Every person below is already built into the engine (`engine/src/kit/people_library.cpp`) and can be named anywhere a cast name is accepted, e.g. `std::make_shared<Actor>("c01_pilot_captain", ...)` or the short alias `"pilot_captain"`. All of them use the house skin, ink stick limbs and the same 3D actor card as `max`, `ivy`, `gus` and `leo`; they turn, walk, talk, sit and drive like the four built-ins. The two children (`c87`, `c88`) are shorter.

| # | code | alias | Arabic name | look |
|---|---|---|---|---|
| 1 | `c01_pilot_captain` | `pilot_captain` | كابتن طيار | navy peaked cap, dark round glasses, black handlebar moustache, navy jacket, 3 gold buttons |
| 2 | `c02_copilot_young` | `copilot_young` | مساعد طيار | short brown hair, white shirt, grey-blue tie, chest pocket |
| 3 | `c03_flight_attendant` | `flight_attendant` | مضيفة طيران | brown bun, navy A-line dress, white collar, red ascot, 3 gold buttons |
| 4 | `c04_air_controller` | `air_controller` | مراقب جوي | short dark hair, black glasses, light blue shirt, navy tie, belt with gold buckle |
| 5 | `c05_astronaut_cmdr` | `astronaut_cmdr` | رائد فضاء | short grey hair, white suit, orange chest patch, blue belt |
| 6 | `c06_ship_captain` | `ship_captain` | قبطان سفينة | navy peaked cap, full grey beard, navy jacket, white collar, 4 gold buttons |
| 7 | `c07_lighthouse_keeper` | `lighthouse_keeper` | حارس فنار | teal knit beanie, full grey beard, yellow raincoat, navy placket |
| 8 | `c08_deep_diver_tech` | `deep_diver_tech` | غواص إنقاذ | short dark hair, stubble, dark wetsuit, yellow harness straps, belt |
| 9 | `c09_fisherman_old` | `fisherman_old` | صياد عجوز | red knit beanie, full white beard, green cardigan, blue trousers hem |
| 10 | `c10_coast_guard` | `coast_guard` | خفر سواحل | navy peaked cap, orange life vest with navy V, 2 buttons, navy hem |
| 11 | `c11_surgeon_chief` | `surgeon_chief` | جراح رئيسي | short grey hair, dark round glasses, white lab coat, teal V, 4 buttons |
| 12 | `c12_doctor_female` | `doctor_female` | طبيبة | brown bob, red round glasses, white lab coat, teal V |
| 13 | `c13_paramedic_male` | `paramedic_male` | مسعف طوارئ | navy peaked cap, blue uniform, red-orange chest patch, belt |
| 14 | `c14_nurse_head` | `nurse_head` | رئيسة تمريض | brown bun, teal A-line dress, white apron with pocket, white collar |
| 15 | `c15_firefighter_capt` | `firefighter_capt` | قائد إطفاء | red peaked cap, black moustache, charcoal jacket, red braces, yellow reflective stripe, gold buttons |
| 16 | `c16_rescue_climber` | `rescue_climber` | منقذ جبال | red beanie, charcoal jacket, orange V, 3 buttons |
| 17 | `c17_pharmacist` | `pharmacist` | صيدلي | short dark hair, round glasses, white coat, mint V, pockets, dark hem |
| 18 | `c18_lab_virologist` | `lab_virologist` | عالمة أوبئة | short black hair, dark glasses, white coat, teal V, dark hem |
| 19 | `c19_dentist` | `dentist` | طبيب أسنان | short brown hair, round glasses, light blue scrubs, chest pocket |
| 20 | `c20_psychiatrist` | `psychiatrist` | طبيب نفسي | bald with wild grey hair, full grey beard, round glasses, brown tweed jacket, red bow tie |
| 21 | `c21_police_chief` | `police_chief` | رئيس شرطة | navy peaked cap, big grey moustache, navy uniform, gold badge, belt |
| 22 | `c22_detective_noir` | `detective_noir` | محقق جنائي | short brown hair, stubble, tan jacket, white shirt, red tie |
| 23 | `c23_traffic_cop` | `traffic_cop` | شرطي مرور | navy peaked cap, dark round glasses, light blue shirt, navy tie, belt |
| 24 | `c24_army_general` | `army_general` | جنرال جيش | olive peaked cap, white side hair, grey moustache, olive uniform, 4 gold buttons, belt |
| 25 | `c25_soldier_young` | `soldier_young` | جندي شاب | green army helmet, olive shirt, belt with silver buckle |
| 26 | `c26_judge_senior` | `judge_senior` | قاضي محكمة | bald with grey side hair, grey moustache, round glasses, black robe, white collar |
| 27 | `c27_lawyer_sharp` | `lawyer_sharp` | محامية ذكية | brown bob, dark glasses, black blazer-dress, white collar, black A-line skirt |
| 28 | `c28_prison_guard` | `prison_guard` | حارس سجن | plain navy peaked cap, grey-blue shirt, belt with silver buckle, navy hem |
| 29 | `c29_spy_agent` | `spy_agent` | عميل سري | short dark hair, dark round glasses, black suit, white shirt, black tie |
| 30 | `c30_security_guard` | `security_guard` | رجل أمن | short dark hair, black goatee and moustache, blue-grey shirt, gold badge, gold buckle |
| 31 | `c31_professor_einstein` | `professor_einstein` | بروفيسور عبقري | wild white hair, big grey moustache, round glasses, grey-brown cardigan |
| 32 | `c32_nasa_director` | `nasa_director` | مدير وكالة فضاء | short grey hair, dark glasses, beige jacket, white shirt, navy tie |
| 33 | `c33_chemist_woman` | `chemist_woman` | عالمة كيمياء | red-orange bob, round glasses, white coat, lavender V, teal hem |
| 34 | `c34_coder_hoodie` | `coder_hoodie` | مبرمج هودي | messy dark fringe, dark glasses, navy hoodie, kangaroo pocket, blue hem |
| 35 | `c35_electrician` | `electrician` | فني كهرباء | yellow hard hat, blue work jacket, belt with gold buckle |
| 36 | `c36_mechanic_garage` | `mechanic_garage` | ميكانيكي | red beanie, stubble, blue coveralls, red chest patch, dark hem |
| 37 | `c37_architect` | `architect` | مهندس معماري | short dark hair, round glasses, grey jacket, white shirt, dark tie |
| 38 | `c38_archaeologist` | `archaeologist` | عالم آثار | brown wide-brim fedora, stubble, tan jacket, white shirt, dark tie, buttons |
| 39 | `c39_astronomer` | `astronomer` | عالم فلك | short grey-brown hair, round glasses, navy sweater, white V, dark tie |
| 40 | `c40_nuclear_tech` | `nuclear_tech` | مهندس نووي | short dark hair, dark glasses, yellow-green shirt, belt with silver buckle |
| 41 | `c41_bank_robber` | `bank_robber` | لص بنوك | black beanie, black-and-white striped shirt, dark hem |
| 42 | `c42_con_artist` | `con_artist` | نصاب محترف | side-part brown hair, black moustache, purple pinstripe suit, red tie |
| 43 | `c43_mafia_don` | `mafia_don` | زعيم مافيا | short dark hair, dark round glasses, black handlebar moustache, black suit, red tie, gold buttons |
| 44 | `c44_hacker_beanie` | `hacker_beanie` | هاكر غامض | dark beanie, black hoodie, kangaroo pocket, white neck |
| 45 | `c45_pickpocket` | `pickpocket` | نشال شوارع | brown flat cap, grey-brown jacket, white collar, buttons, dark hem |
| 46 | `c46_smuggler_dock` | `smuggler_dock` | مهرب موانئ | green beanie, dark brown full beard, dark green jacket, white collar, dark tie |
| 47 | `c47_prisoner_orange` | `prisoner_orange` | سجين هارب | short dark hair, stubble, orange jumpsuit, chest pocket, belt line |
| 48 | `c48_suspicious_stranger` | `suspicious_stranger` | غريب غامض | short dark hair, red scarf around the neck, black jacket, white collar |
| 49 | `c49_jewel_thief` | `jewel_thief` | سارقة مجوهرات | black bob, dark glasses, black top, white V, red belt, 2 gold buttons |
| 50 | `c50_bounty_hunter` | `bounty_hunter` | صائد جوائز | brown wide-brim hat, full dark brown beard, brown jacket, dark tie, gold buttons |
| 51 | `c51_ceo_billionaire` | `ceo_billionaire` | ملياردير تقني | short dark hair, black jacket, white collar insert, blue hem |
| 52 | `c52_banker_classic` | `banker_classic` | مصرفي ثري | short dark hair, gold round glasses, navy suit, green tie, 4 gold buttons |
| 53 | `c53_news_anchor` | `news_anchor` | مذيع أخبار | short dark hair, navy suit, white shirt, red tie |
| 54 | `c54_journalist_field` | `journalist_field` | صحفية ميدانية | brown hair, tan jacket with pockets, white shirt, buttons |
| 55 | `c55_politician_mayor` | `politician_mayor` | عمدة مدينة | short grey hair, navy suit, white shirt, blue tie, 3 gold buttons |
| 56 | `c56_diplomat_woman` | `diplomat_woman` | دبلوماسية | brown bun, maroon A-line dress, white collar, 2 gold buttons |
| 57 | `c57_stock_trader` | `stock_trader` | سمسار بورصة | brown hair, light blue shirt, red suspenders, yellow tie |
| 58 | `c58_hotel_manager` | `hotel_manager` | مدير فندق | dark hair, black moustache, burgundy jacket, white shirt, black bow tie, 3 gold buttons |
| 59 | `c59_auctioneer` | `auctioneer` | مدير مزاد | grey side-part hair, round glasses, grey moustache, charcoal jacket, red bow tie, 4 gold buttons |
| 60 | `c60_secretary_office` | `secretary_office` | سكرتيرة تنفيذية | brown bun, round glasses, mustard blouse, dark belt, navy A-line skirt |
| 61 | `c61_taxi_driver` | `taxi_driver` | سائق تاكسي | navy flat cap, black moustache, dark grey jacket, yellow V |
| 62 | `c62_barber_vintage` | `barber_vintage` | حلاق كلاسيك | brown side-part hair, black moustache, white shirt with red stripes, black bow tie, dark hem |
| 63 | `c63_baker_master` | `baker_master` | خباز محترف | tall white chef toque, white jacket, cream apron panel, buttons |
| 64 | `c64_butcher_apron` | `butcher_apron` | جزار السوق | short dark hair, stubble, white coat, light grey collar, apron, buttons |
| 65 | `c65_barista_cafe` | `barista_cafe` | باريتسا كافيه | brown beanie, cream shirt, green apron with straps, dark belt, blue hem |
| 66 | `c66_waiter_formal` | `waiter_formal` | جرسون مطعم | short dark hair, black vest, white shirt, red bow tie, 3 white buttons, dark hem |
| 67 | `c67_librarian_glasses` | `librarian_glasses` | أمينة مكتبة | brown bun, round glasses, green cardigan, white collar, long brown skirt |
| 68 | `c68_farmer_straw` | `farmer_straw` | مزارع | straw wide-brim hat, red plaid shirt, blue overall straps, belt, blue hem |
| 69 | `c69_plumber_overall` | `plumber_overall` | سباك | red baseball cap, black moustache, red shirt, blue overall straps, belt, blue hem |
| 70 | `c70_delivery_courier` | `delivery_courier` | مندوب توصيل | green cap, green shirt, yellow chest patch, dark belt, dark hem |
| 71 | `c71_victorian_gent` | `victorian_gent` | نبيل فيكتوري | dark side-part hair, brown handlebar moustache and mutton chops, black jacket, dark red bow tie, 4 gold buttons |
| 72 | `c72_victorian_lady` | `victorian_lady` | سيدة تاريخية | brown bun, straw wide-brim hat, burgundy long dress, white collar, 4 gold buttons |
| 73 | `c73_explorer_safari` | `explorer_safari` | مستكشف غابات | khaki wide-brim hat, dark moustache, khaki field jacket with pockets, belt, dark hem |
| 74 | `c74_gold_miner` | `gold_miner` | منقّب ذهب | brown wide-brim hat, full brown beard, tan jacket, red suspenders, gold buttons, dark hem |
| 75 | `c75_train_conductor` | `train_conductor` | كمساري قطار | navy peaked cap, big grey moustache, navy jacket, red bow tie, gold buttons |
| 76 | `c76_pirate_captain` | `pirate_captain` | قرصان بحار | red polka-dot bandana, full black beard, maroon coat, white collar, 3 gold buttons, belt |
| 77 | `c77_alchemist_old` | `alchemist_old` | خيميائي قديم | wild white hair, round glasses, full grey beard, purple coat, white collar, 3 gold buttons, belt |
| 78 | `c78_cowboy_sheriff` | `cowboy_sheriff` | شريف غربي | brown wide-brim hat, black moustache, brown jacket, white collar, 2 gold buttons, blue hem |
| 79 | `c79_reporter_1920s` | `reporter_1920s` | مراسل 1920 | brown flat cap, cream shirt, dark brown suspenders and tie, dark hem |
| 80 | `c80_inventor_1900s` | `inventor_1900s` | مخترع قديم | wild white hair, gold round glasses, brown jacket, white shirt, 3 buttons |
| 81 | `c81_grandpa_warm` | `grandpa_warm` | جد طيب | bald with white side tufts, round glasses, white moustache, green cardigan, white collar, buttons |
| 82 | `c82_grandma_scarf` | `grandma_scarf` | جدة طيبة | mauve polka-dot headscarf, round glasses, long purple-grey dress, white collar, buttons |
| 83 | `c83_dad_casual` | `dad_casual` | أب عادي | short brown hair, stubble, blue casual shirt, dark belt with gold buckle, buttons, blue hem |
| 84 | `c84_mom_warm` | `mom_warm` | أم | brown shoulder-length hair, terracotta top, white collar, green A-line skirt |
| 85 | `c85_teen_boy_cap` | `teen_boy_cap` | شاب مراهق | blue baseball cap, red-orange hoodie, kangaroo pocket, white collar, blue hem |
| 86 | `c86_teen_girl_ponytail` | `teen_girl_ponytail` | بنت مراهقة | light-brown ponytail, yellow top, white collar, blue A-line skirt |
| 87 | `c87_kid_boy_curious` | `kid_boy_curious` | طفل فضولي | kid size, brown messy fringe, blue-and-white striped t-shirt, dark hem |
| 88 | `c88_kid_girl_pigtails` | `kid_girl_pigtails` | طفلة بضفيرتين | kid size, brown pigtails, pink top, pink A-line skirt |
| 89 | `c89_college_student` | `college_student` | طالب جامعي | long dark-brown hair, round glasses, maroon sweater, white collar, dark hem |
| 90 | `c90_neighbor_grumpy` | `neighbor_grumpy` | جار متذمر | bald with grey side hair, full grey beard and moustache, beige cardigan, brown suspenders, buttons |
| 91 | `c91_boxer_coach` | `boxer_coach` | مدرب ملاكمة | blue-grey flat cap, grey tank top, white towel round the neck, dark hem |
| 92 | `c92_marathon_runner` | `marathon_runner` | عدّاء ماراثون | red headband, short dark hair, blue singlet with white race bib, dark hem |
| 93 | `c93_football_referee` | `football_referee` | حكم مباراة | short dark hair, white shirt with black vertical stripes, black collar, dark hem |
| 94 | `c94_mountaineer` | `mountaineer` | متسلق إيفرست | blue ribbed beanie, dark round glasses, dark brown full beard, red puffer vest, yellow V, dark hem |
| 95 | `c95_painter_artist` | `painter_artist` | رسام فنان | black beret, dark goatee and moustache, white-and-navy striped shirt, red neckerchief, dark hem |
| 96 | `c96_musician_jazz` | `musician_jazz` | عازف جاز | short dark hair, dark round glasses, purple suit, yellow shirt and tie, 2 gold buttons |
| 97 | `c97_film_director` | `film_director` | مخرج سينما | black beret, dark glasses, full brown beard, olive jacket, white collar, buttons, dark hem |
| 98 | `c98_tourist_camera` | `tourist_camera` | سائح فضولي | straw wide-brim hat with blue band, dark round glasses, teal polka-dot shirt, dark hem |
| 99 | `c99_shopper_woman` | `shopper_woman` | متسوقة | brown bob, coral top with white hanging scarf, green A-line skirt |
| 100 | `c100_commuter_man` | `commuter_man` | موظف عادي | short dark hair, grey suit, white shirt, blue tie, 3 buttons, dark hem |

Notes for directors: hats are drawn with the head (peaked caps, beanies, hard hats, wide-brim hats, flat caps, berets, bandanas, headscarves, headbands, the chef toque); beards and moustaches turn with the face; skirts are drawn over the lower torso and are not cut away. Glasses are the house round frames (dark lenses for shades; rectangular frames are approximated as round). The four frowning faces in the catalogue (`lighthouse_keeper`, `army_general`, `professor_einstein`, `neighbor_grumpy`) are moods, not looks: give them `.face = "stern"` or `"angry"` when you want that scowl, or `"cheerful"` for a smile.
