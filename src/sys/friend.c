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
  shoot 0|1 x y z | face x z | say words | auto (its own mind again) | now
*/
#define friend_sight 20.0f          // metres
#define friend_hearing 8.0f
#define friend_eyes 0.4f            // of its height over its middle
#define friend_orders_most 16
#define friend_gives_up 14.0        // seconds an order takes at most
#define friend_aims 0.3             // seconds from turning to it to shooting
#define friend_shoots 1.2           // and all of it: a gun takes a moment, aimed yet

typedef struct {
    char words[friend_orders_most][96];
    int count;
    long read;                      // bytes of its file so far
    double began;                   // when it began the first of them
    byte step;
    char did[128], how[48];
} friend_mind;
static friend_mind friend_orders;

static void friend_done(const char* how) {
    friend_mind* f = &friend_orders;
    snprintf(f->did, sizeof(f->did), "%s, %s", f->words[0], how);
    memmove(f->words[0], f->words[1], sizeof(f->words) - sizeof(f->words[0]));
    f->count--;
    f->began = f->step = 0;
    f->how[0] = 0;
}

static void friend_reads(void) {
    friend_mind* f = &friend_orders;
    FILE* file = fopen(zoles_friend, "rb");
    if (!file) {
        return;
    }
    fseek(file, f->read, SEEK_SET);
    char line[96];
    while (f->count < friend_orders_most && fgets(line, sizeof(line), file)) {
        const size_t length = strcspn(line, "\r\n");
        if (!line[length]) {
            break;                  // still being written
        }
        f->read = ftell(file);
        line[length] = 0;
        if (!strcmp(line, "now")) {
            f->count = f->step = 0;
            f->began = 0;
        } else if (length) {
            snprintf(f->words[f->count++], sizeof(f->words[0]), "%s", line);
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
    const friend_mind* f = &friend_orders;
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
        snprintf(what, sizeof(what), "%s chamber %i up %.1f", zox_has(e, LevelLift) ? "lift" : "door", zox_getv(e, LevelSection),
            zox_getv(e, Position3D).y - zox_getv(e, LevelRest).y);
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

// the first of its orders. 0: it's up to its own mind
static byte friend_obeys(pal_mind* m) {
    ecs* world = m->world;
    friend_mind* f = &friend_orders;
    const double now = zox_current_time;
    const char* words = f->words[0];
    float3 at = float3_zero;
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
            friend_done("ok");
        }
        return 0;
    }
    if (!strncmp(words, "stay", 4)) {
        if (f->count > 1) {
            friend_done("ok");
        }
    } else if (!strncmp(words, "follow", 6)) {
        const entity character = zox_get_link(world, zox_players[0], CharacterLink);
        if (f->count > 1) {
            friend_done("ok");
        } else if (zox_valid(character)) {
            at = zox_getv(character, Position3D);
            at.y -= zox_getv(character, Bounds3D).y;
            snprintf(f->how, sizeof(f->how), "%s", pal_goes(m, at, 1.6f) ? "there's a way" : "no way to them");
        }
    } else if (!strncmp(words, "say ", 4)) {
        for (byte i = 0; i < players_playing; i++) {
            spawn_toast(world, zox_get_link(world, zox_players[i], CanvasLink), words + 4);
        }
        friend_done("ok");
    } else if (!strncmp(words, "jump", 4)) {
        zox_add(m->e, TriggerJump);
        friend_done("ok");
    } else if (!strncmp(words, "drop", 4)) {
        body_let_go(world, m->e);
        friend_done("ok");
    } else if (sscanf(words, "face %f %f", &at.x, &at.z) == 2) {
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = 1000;
        if (takes > 0.8) {
            friend_done("ok");
        }
    } else if (sscanf(words, "walk %f %f", &at.x, &at.z) == 2) {
        m->way = (float3) { at.x, m->feet.y, at.z };
        m->close = 0.15f;
        if (pal_across(m->feet, m->way) < 0.2f) {
            friend_done("there");
        }
    } else if (sscanf(words, "go %f %f %f", &at.x, &at.y, &at.z) == 3) {
        if (pal_across(m->feet, at) < 0.25f && fabsf(m->feet.y - at.y) < 0.6f) {
            friend_done("there");
        } else if (!pal_goes(m, at, 0.2f)) {
            m->way = m->feet;
            if (takes > 1.5) {
                friend_done("no way there");
            }
        }
    } else if (!strncmp(words, "grab", 4)) {
        entity crate = 0;
        float closest = 1000;
        zox_each_begin(Loose3D);
            const float away = float3_distance(zox_getv(e, Position3D), m->feet);
            if (away < closest) {
                closest = away;
                crate = e;
            }
        zox_each_end();
        if (!crate) {
            friend_done("no crate");
        } else if (body_holds(world, m->e, crate)) {
            zox_setv(m->e, PalTries, 0);
            friend_done("got it");
        } else {
            at = pal_crate_feet(world, crate);
            if (pal_across(m->feet, at) < pal_grabs && fabsf(m->feet.y - at.y) < 0.6f) {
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
                    friend_done("no way to it");
                }
            }
        }
    } else if (sscanf(words, "put %f %f %f", &at.x, &at.y, &at.z) == 3) {
        entity crate = 0;
        zox_each_begin(Loose3D);
            crate = body_holds(world, m->e, e) ? e : crate;
        zox_each_end();
        if (!crate) {
            friend_done("it holds nothing");
        } else if (pal_across(zox_getv(crate, Position3D), at) < 0.25f) {
            body_let_go(world, m->e);
            friend_done("it's there");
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
            friend_done("shot");
        }
    } else {
        friend_done("not an order");
    }
    if (f->count && f->began && now - f->began > friend_gives_up && strncmp(words, "stay", 4) && strncmp(words, "follow", 6)) {
        friend_done("gave up");
    }
    return 1;
}

static byte friend_decides(pal_mind* m) {
    if (!zoles_friend[0]) {
        return 0;
    }
    ecs* world = m->world;
    friend_reads();
    const byte obeys = friend_orders.count && friend_obeys(m);
    friend_writes(m, zox_getv(m->e, Position3D));
    if (!friend_orders.count && !obeys) {
        m->way = m->feet;       // it waits to be told
        m->close = 0.2f;
        return 1;
    }
    return obeys;
}
