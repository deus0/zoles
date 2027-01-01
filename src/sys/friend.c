/*
A pal somebody else plays, from outside the game: a program, by two files (--friend <file>)

What it senses is written to <file>.sees with each thought of it. Its eyes see all round it as far as friend_sight with no wall between
(the senses' sense_line_clear), a friend it doesn't see it hears close by, and what doesn't walk off it remembers:
  time s | me at x y z faces deg holds 0|1 | doing <order>, <how it goes> | did <the last one>, <how it went>
  friend|crate|plate|door|lift|portal .. at x y z away m seen|heard|known
  panel at x y z faces x y z away m: takes a portal where it's looking
  wall deg m: how far off a wall is, every 30 degrees from north by east
Its orders are lines added to <file>, done one after another, a new `now` first drops those before:
  go x y z | walk x z (straight on, off an edge too) | follow | stay | grab | put x y z (what it holds, on there) | drop | jump |
  shoot 0|1 x y z | face x z | push x y z (the button there) | wait seconds | until on|off x y z (the switch, door or lift closest to that) |
  sync (till the other robot's come to one too) | grab kind (the closest of these) | say words | auto (its own mind again) | now
A friend's ping gives it a few of them as well (eve/ping.c), and a level's play both robots theirs (--plays, sys/play.c)
*/
#define friend_sight 20.0f          // metres
#define friend_hearing 8.0f
#define friend_eyes 0.4f            // of its height over its middle
#define friend_gives_up 25.0        // seconds an order takes at most
#define pal_pushes_from 0.8f        // metres from a button it pushes it at
#define friend_aims 0.3             // seconds from turning to it to shooting
#define friend_shoots 1.2           // and all of it: a gun takes a moment, aimed yet

static friend_mind* friend_mind_of(ecs* world, entity e) {
    return &zox_getm(e, PalOrders)->value;
}

static void friend_done(friend_mind* f, const char* how) {
    snprintf(f->did, sizeof(f->did), "%.60s, %s", f->words[0], how);
    memmove(f->words[0], f->words[1], sizeof(f->words) - sizeof(f->words[0]));
    f->count--;
    f->began = f->stood = f->step = 0;
    f->how[0] = 0;
}

// one more order, 0 with no room for it
static byte friend_told(friend_mind* f, const char* words) {
    if (f->count == friend_orders_most) {
        return 0;
    }
    snprintf(f->words[f->count++], sizeof(f->words[0]), "%s", words);
    return 1;
}

// before all it's been told: what it let go of, taken again
static void friend_first(friend_mind* f, float3 at) {
    if (f->count < friend_orders_most) {
        memmove(f->words[1], f->words[0], f->count++ * sizeof(f->words[0]));
        snprintf(f->words[0], sizeof(f->words[0]), "grab at %.2f %.2f %.2f", at.x, at.y, at.z);
        f->began = f->step = 0;
        f->stood = 0;
    }
}

static void friend_forgets(friend_mind* f) {
    f->count = f->step = 0;
    f->began = 0;
}

static void friend_reads(ecs* world, entity e) {
    friend_mind* f = friend_mind_of(world, e);
    FILE* file = fopen(zoles_friend, "rb");
    if (!file) {
        return;
    }
    fseek(file, zox_getv(e, OrdersRead), SEEK_SET);
    char line[64];
    while (f->count < friend_orders_most && fgets(line, sizeof(line), file)) {
        const size_t length = strcspn(line, "\r\n");
        if (!line[length]) {
            break;                  // still being written
        }
        zox_setm(e, OrdersRead, (int) ftell(file));
        line[length] = 0;
        if (!strcmp(line, "now")) {
            friend_forgets(f);
        } else if (length) {
            friend_told(f, line);
        }
    }
    fclose(file);
}

// a line of something it knows of, 0 if it doesn't
static byte friend_senses(FILE* file, ecs* world, float3 eyes, entity e, const char* what, float3 at, float off, byte moves) {
    const float3 to = float3_sub(eyes, at);
    const float away = float3_length(to);
    // to just before it: what's solid of it isn't in the way of itself
    const byte seen = away < friend_sight && (away <= off || sense_line_clear(world, 0, eyes, float3_add(at, float3_scale(to, off / away))));
    if (seen && !moves) {
        zox_setv(e, PalSaw, at);
    }
    const byte heard = moves && away < friend_hearing;
    if (!seen && !heard && (moves || !zox_has(e, PalSaw))) {
        return 0;
    }
    fprintf(file, "%s at %.2f %.2f %.2f away %.1f %s\n", what, at.x, at.y, at.z, away, seen ? "seen" : heard ? "heard" : "known");
    return 1;
}

// what takes portals round it: a place on each, by looking about
static void friend_looks(FILE* file, ecs* world, float3 eyes) {
    collider_boxes3 boxes = collider_boxes3_gather(world);
    float3 told[24];
    int count = 0;
    for (int ring = -3; ring <= 4; ring++) {
        for (int i = 0; i < 48; i++) {
            const float turn = i * 7.5f * degreesToRadians, up = ring * 15 * degreesToRadians;
            const float3 way = { sinf(turn) * cosf(up), sinf(up), cosf(turn) * cosf(up) };
            float along;
            float3 normal;
            const int hit = collider_boxes3_ray(&boxes, eyes, float3_add(eyes, float3_scale(way, friend_sight)), &along, &normal);
            if (hit < 0) {
                continue;
            }
            const float3 at = float3_add(eyes, float3_scale(way, friend_sight * along));
            if (!ring && !(i % 4)) {
                fprintf(file, "wall %.0f %.1f\n", i * 7.5f, friend_sight * along);
            }
            byte known = count == 24 || zox_has(boxes.entities[hit], PortalProof);
            for (int j = 0; j < count; j++) {
                known |= float3_distance(told[j], at) < 1.5f;
            }
            if (!known) {
                told[count++] = at;
                fprintf(file, "panel at %.2f %.2f %.2f faces %.0f %.0f %.0f away %.1f\n", at.x, at.y, at.z, normal.x, normal.y, normal.z, friend_sight * along);
            }
        }
    }
    collider_boxes3_dispose(&boxes);
}

static void friend_writes(const pal_mind* m, const float3 position) {
    ecs* world = m->world;
    const friend_mind* f = friend_mind_of(world, m->e);
    char path[300], done[300];
    snprintf(done, sizeof(done), "%s.sees", zoles_friend);
    snprintf(path, sizeof(path), "%s.new", zoles_friend);
    FILE* file = fopen(path, "w");
    if (!file) {
        return;
    }
    const float3 face = float4_rotate_float3(zox_getv(m->e, Rotation3D), float3_forward);
    float3 eyes = position;
    eyes.y += robot_height * friend_eyes;
    byte holds = 0;
    zox_each_begin(Loose3D);
        holds |= body_holds(world, m->e, e);
    zox_each_end();
    fprintf(file, "time %.1f\nme at %.2f %.2f %.2f faces %.0f holds %i\ndoing %s, %s\ndid %s\n", zox_current_time, m->feet.x, m->feet.y, m->feet.z,
        atan2f(face.x, face.z) * radians_to_degrees, holds, f->count ? f->words[0] : "nothing", f->how, f->did);
    char what[80];
    zox_each_begin(CapsuleBody);
        if (e != m->e && zox_has(e, Character3)) {
            const entity camera = zox_get_link(world, e, CameraLink);
            const float3 look = zox_valid(camera) ? float4_rotate_float3(zox_getv(camera, Rotation3D), (float3) { 0, 0, -1 }) : float3_zero;
            snprintf(what, sizeof(what), "friend looks %.0f %.0f", atan2f(look.x, look.z) * radians_to_degrees, asinf(clampf(look.y, -1, 1)) * radians_to_degrees);
            friend_senses(file, world, eyes, e, what, zox_getv(e, Position3D), 0, 1);
        }
    zox_each_end();
    zox_each_begin(Loose3D);
        snprintf(what, sizeof(what), "crate chamber %i%s", zox_has(e, LevelSection) ? zox_getv(e, LevelSection) : 0, body_holds(world, m->e, e) ? " mine" : "");
        friend_senses(file, world, eyes, e, what, zox_getv(e, Position3D), 0.2f, 0);
    zox_each_end();
    zox_each_begin(LevelSwitch);
        snprintf(what, sizeof(what), "plate chamber %i by %s %s", zox_getv(e, LevelSection), zox_has(e, SwitchAll) ? "all" : zox_has(e, SwitchCrate) ? "crate" : "any",
            zox_has(e, SwitchOn) ? "on" : "off");
        friend_senses(file, world, eyes, e, what, float3_add(zox_getv(e, LevelRest), (float3) { 0, 0.1f, 0 }), 0, 0);
    zox_each_end();
    zox_each_begin(LevelRise);
        snprintf(what, sizeof(what), "%s chamber %i open %.1f", zox_has(e, LevelLift) ? "lift" : "door", zox_getv(e, LevelSection),
            zox_getv(e, LevelPhase));
        friend_senses(file, world, eyes, e, what, zox_getv(e, LevelRest), 0.5f, 0);
    zox_each_end();
    zox_each_begin(Portal);
        const float3 out = float4_rotate_float3(zox_getv(e, Rotation3D), (float3) { 0, 0, 1 });
        const char* whose = !zox_has(e, PortalSlot) ? "the level's" : portal_cast_of(world, m->e, zox_getv(e, PortalSlot)) == e ? "mine" : "friend's";
        snprintf(what, sizeof(what), "portal %s %i %s out %.0f %.0f %.0f", whose, zox_has(e, PortalSlot) ? zox_getv(e, PortalSlot) : 0,
            zox_valid(zox_get_link(world, e, PortalLink)) ? "open" : "shut", out.x, out.y, out.z);
        friend_senses(file, world, eyes, e, what, zox_getv(e, Position3D), 0.1f, 0);
    zox_each_end();
    friend_looks(file, world, eyes);
    fprintf(file, "end\n");
    fclose(file);
    remove(done);
    rename(path, done);
}

#define friend_stands 0.6           // seconds
#define friend_lifts 1.0
#define friend_against 0.4          // up against a counter, as close as it gets
#define friend_settles 1.3
#define friend_off 0.35f            // metres
#define friend_puts_from 1.5f       // metres
#define friend_waits_most 150.0      // seconds for what's up to the other one

static byte friend_waits(const char* words) {
    return !strncmp(words, "sync", 4) || !strncmp(words, "until", 5);
}

// have all robots come to this many syncs
static byte friend_synced(ecs* world, byte count) {
    byte all = 1;
    zox_each_begin(PalOrders);
        all &= zox_get(e, PalOrders)->value.synced >= count;
    zox_each_end();
    return all;
}

// is the switch, the door or the lift closest to a place on: a door all open, a lift up
static byte friend_sees_on(ecs* world, float3 at) {
    float closest = FLT_MAX;
    byte on = 0;
    zox_each_begin(LevelRest);
        const byte moves = zox_has(e, LevelPhase);
        const float away = float3_distance(zox_getv(e, LevelRest), at);
        if ((moves || zox_has(e, LevelSwitch)) && away < closest) {
            closest = away;
            on = moves ? zox_getv(e, LevelPhase) > 0.95f && zox_getv(e, LevelPhase) < 1.05f : zox_has(e, SwitchOn);
        }
    zox_each_end();
    return on;
}

// the ground a bit this side of a place
static float3 pal_short_of(const pal_mind* m, float3 at) {
    const float away = fmaxf(0.01f, pal_across(m->feet, at));
    return (float3) { at.x + (m->feet.x - at.x) * 0.4f / away, m->feet.y, at.z + (m->feet.z - at.z) * 0.4f / away };
}

// the first of its orders. 0: it's up to its own mind
static byte friend_obeys(pal_mind* m) {
    ecs* world = m->world;
    friend_mind* f = friend_mind_of(world, m->e);
    const double now = zox_current_time;
    const char* words = f->words[0];
    float3 at = float3_zero;
    char what[8] = "";
    int slot = 0;
    if (!f->began) {
        f->began = now;
    }
    const double takes = now - f->began;
    snprintf(f->how, sizeof(f->how), "%.1f s", takes);
    m->way = m->feet;
    m->close = 0.2f;
    if (!strncmp(words, "auto", 4)) {
        if (f->count > 1) {
            friend_done(f, "ok");
        }
        return 0;
    }
    if (!strncmp(words, "stay", 4)) {
        if (f->count > 1) {
            friend_done(f, "ok");
        }
    } else if (!strncmp(words, "follow", 6)) {
        const entity character = zox_get_link(world, zox_players[0], CharacterLink);
        if (f->count > 1) {
            friend_done(f, "ok");
        } else if (zox_valid(character)) {
            at = zox_getv(character, Position3D);
            at.y -= zox_getv(character, Bounds3D).y;
            snprintf(f->how, sizeof(f->how), "%s", pal_goes(m, at, 1.6f) ? "there's a way" : "no way to them");
        }
    } else if (!strncmp(words, "say ", 4)) {
        for (byte i = 0; i < players_playing; i++) {
            spawn_toast(world, zox_get_link(world, zox_players[i], CanvasLink), words + 4);
        }
        friend_done(f, "ok");
    } else if (!strncmp(words, "jump", 4)) {
        zox_add(m->e, TriggerJump);
        friend_done(f, "ok");
    } else if (!strncmp(words, "drop", 4)) {
        body_let_go(world, m->e);
        if (takes > 1) {            // it falls by its hands, turned at once they knock it off
            friend_done(f, "ok");
        }
    } else if (sscanf(words, "face %f %f", &at.x, &at.z) == 2) {
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = 1000;
        if (takes > 0.8) {
            friend_done(f, "ok");
        }
    } else if (sscanf(words, "walk %f %f", &at.x, &at.z) == 2) {
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = 0.15f;
        if (pal_across(m->feet, m->way) < 0.2f) {
            friend_done(f, "there");
        }
    } else if (sscanf(words, "go %f %f %f", &at.x, &at.y, &at.z) == 3) {
        if (pal_across(m->feet, at) < 0.25f && fabsf(m->feet.y - at.y) < 0.6f) {
            friend_done(f, "there");
        } else if (!pal_goes(m, at, 0.2f)) {
            m->way = m->feet;
            if (takes > 1.5) {
                friend_done(f, "no way there");
            }
        }
    } else if (sscanf(words, "push %f %f %f", &at.x, &at.y, &at.z) == 3) {
        const byte there = pal_across(m->feet, at) < pal_pushes_from;
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = pal_pushes_from;
        if (there && level_button_push(world, m->e, robot_reach)) {
            friend_done(f, "pushed");
        } else if (!there && !pal_goes(m, pal_short_of(m, at), 0.1f)) {     // it's on a wall: to the ground before that
            m->way = (float3) { at.x, m->feet.y, at.z };        // it's on a wall, which hides it from the ways: straight to it
            m->close = pal_pushes_from;
        }
    } else if (!strncmp(words, "wait ", 5)) {
 
         if (takes > atof(words + 5)) {
            friend_done(f, "ok");
        }
    } else if (!strncmp(words, "sync", 4)) {
        f->synced += !f->step;
        f->step = 1;
        if (friend_synced(world, f->synced)) {
            friend_done(f, "ok");
        }
    } else if (sscanf(words, "until %7s %f %f %f", what, &at.x, &at.y, &at.z) == 4) {
        if (friend_sees_on(world, at) == !strcmp(what, "on")) {
            friend_done(f, "it is");
        }
    } else if (!strncmp(words, "grab", 4)) {
        entity crate = 0;
        float closest = 1000;
        float3 from = m->feet;
        const byte placed = sscanf(words, "grab at %f %f %f", &from.x, &from.y, &from.z) == 3;
        const char* kind = words[4] && !placed ? words + 5 : "";
        zox_each_begin(Loose3D);
            const entity is = zox_get_link(world, e, LevelKindLink);
            if (kind[0] && !(zox_valid(is) && !strcmp(zox_get(is, ZoxName)->value, kind))) {
                continue;
            }
            const float away = float3_distance(zox_getv(e, Position3D), from);
            if (away < closest) {
                closest = away;
                crate = e;
            }
        zox_each_end();
        if (!crate) {
            friend_done(f, "no crate");
        } else if (body_holds(world, m->e, crate)) {
            // its hands take a moment to have it, walked off with sooner it's lost
            m->way = m->feet;
            f->stood = f->stood ? f->stood : now;
            if (now - f->stood > friend_lifts) {
                zox_setv(m->e, PalTries, 0);
                friend_done(f, "got it");
            }
        } else {
            at = pal_crate_feet(world, crate);
            const float over = at.y - m->feet.y, across = pal_across(m->feet, at);
            if (across < friend_puts_from && across > pal_grabs && over > 0.3f && over < robot_reach) {
                m->way = (float3) { at.x, m->feet.y, at.z };        // on a counter: up against that
                m->close = pal_grabs - 0.05f;
                if (++f->step % 14 < 10 && across < robot_reach) {
                    body_hold(world, m->e, crate);
                }
            } else if (across < pal_grabs && over > -0.6f && over < robot_reach) {
                m->way = at;
                m->close = 10;
                if (++f->step % 14 < 10) {
                    body_hold(world, m->e, crate);
                } else {
                    pal_goes_round(m, at);
                }
            } else if (!pal_goes(m, at, pal_grabs - 0.05f)) {
                m->way = m->feet;
                if (takes > 1.5) {
                    friend_done(f, "no way to it");
                }
            }
        }
    } else if (sscanf(words, "put %f %f %f", &at.x, &at.y, &at.z) == 3) {
        entity crate = 0;
        zox_each_begin(Loose3D);
            crate = body_holds(world, m->e, e) ? e : crate;
        zox_each_end();
        const entity had = zox_valid(f->puts) ? f->puts : crate;
        if (f->step == 2) {
            // let go of: on its place once it lies still, or it's another try. Where it was found: a maker took it
            m->way = m->feet;
            if (now - f->stood > friend_settles) {
                const float3 is = zox_valid(had) ? zox_getv(had, Position3D) : at;
                f->puts = 0;
                if (!zox_valid(had) || pal_across(is, at) < friend_off || float3_distance(is, zox_getv(had, LevelRest)) < 0.2f || is.y < at.y - 1 || f->tries++ > 2) {
                    f->tries = 0;
                    friend_done(f, "it's there");
                } else {
                    friend_first(f, is);
                }
            }
        } else if (!crate) {
            friend_done(f, "it holds nothing");
        } else if (pal_across(m->feet, at) < pal_across(m->feet, zox_getv(crate, Position3D)) + (f->step || zox_getv(m->e, PalStalled) > friend_against ? 0.25f : 0.12f)) {
            // it's held out ahead of it, over its place. Still first, or it swings off and is walked into as it lands
            m->way = (float3) { at.x, m->feet.y, at.z };
            m->close = 1000;
            if (!f->step) {
                f->step = 1;
                f->stood = now;
            } else if (now - f->stood > friend_stands && float3_length(zox_getv(crate, Velocity3D)) < 0.25f) {
                body_let_go(world, m->e);
                f->puts = crate;
                f->stood = now;
                f->step = 2;
            }
        } else if (pal_across(m->feet, at) < friend_puts_from) {
            m->way = (float3) { at.x, m->feet.y, at.z };        // straight to it, up against a counter it goes on
            m->close = pal_across(m->feet, zox_getv(crate, Position3D));
        } else if (!pal_goes(m, at, 0.05f)) {
            m->way = m->feet;
        }
    } else if (sscanf(words, "shoot %i %f %f %f", &slot, &at.x, &at.y, &at.z) == 4) {
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = 1000;
        zox_setv(m->e, RaycastAim, at);
        if (!f->step && takes > friend_aims) {
            zoles_shoot_slot(world, m->e, slot != 0);
            f->step = 1;
        } else if (takes > friend_shoots) {
            zox_remove(m->e, RaycastAim);
            friend_done(f, "shot");
        }
    } else {
        friend_done(f, "not an order");
    }
    if (f->count && f->began && now - f->began > (friend_waits(words) ? friend_waits_most : friend_gives_up) && strncmp(words, "stay", 4) && strncmp(words, "follow", 6) && strncmp(words, "wait", 4)) {
        friend_done(f, "gave up");
    }
    return 1;
}

// what an order went wrong with isn't any of these
static byte friend_went_well(const friend_mind* f) {
    return !strstr(f->did, "no way") && !strstr(f->did, "gave up") && !strstr(f->did, "no crate") && !strstr(f->did, "nothing") && !strstr(f->did, "not an order");
}

// by its orders. 0: it's up to its own mind
static byte friend_decides(pal_mind* m) {
    ecs* world = m->world;
    const byte by_program = zox_has(m->e, OrdersRead);
    if (by_program) {
        friend_reads(world, m->e);
    }
    friend_mind* f = friend_mind_of(world, m->e);
    const int had = f->count;
    const byte obeys = had && friend_obeys(m);
    if (zoles_scripted && obeys && f->count < had) {
        zox_log("[play] [%c] %s", 'a' + f->which, f->did);
        if (!friend_went_well(f)) {
            zox_add(m->e, PalFailed);
        }
    }
    if (by_program) {
        friend_writes(m, zox_getv(m->e, Position3D));
    }
    if ((by_program || zoles_scripted) && !f->count && !obeys) {
        m->way = m->feet;       // it waits to be told
        m->close = 0.2f;
        return 1;
    }
    return obeys;
}
