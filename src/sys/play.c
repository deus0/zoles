// --plays: both robots play the level by its file, res/plays/<level>.play, as players would: they walk, jump, push, carry and shoot. A line an order of
//  sys/friend.c with whose it is before it, "a go 1 0 2", "b push 3 1 0"; "both" is for both. Its last plates all on, it's solved
//  - a chamber's is made of its puzzles' plays, and the hub's of the whole game's: there, through each chamber and back
#define play_settles 2.0            // seconds
#define play_most 400.0

#define play_rests 1.0              // seconds, from one part's last order to the next part

static FILE* play_open(const char* name) {
    char path[300];
    snprintf(path, sizeof(path), "%s/plays/%s.play", resources_path_game, name);
    FILE* file = fopen(path, "r");
    if (!file) {
        zox_loge("[play] there's no [%s]", path);
    }
    return file;
}

// a play of parts, a line each: "part office_2 0 0 12.8", another play and where its level is in this one. The one at index of them all, theirs in it too:
//  0 if there are fewer, and index is then less by as many as there are
static byte play_part(const char* name, float3 at, int* index, play_piece* part) {
    FILE* file = play_open(name);
    if (!file) {
        return 0;
    }
    char line[256];
    byte parts = 0, found = 0;
    while (!found && fgets(line, sizeof(line), file)) {
        char its[32];
        float3 off = float3_zero;
        if (sscanf(line, "part %31s %f %f %f", its, &off.x, &off.y, &off.z) >= 1) {
            parts = 1;
            found = play_part(its, float3_add(at, off), index, part);
        }
    }
    fclose(file);
    if (!parts && !(*index)--) {
        snprintf(part->name, sizeof(part->name), "%s", name);
        part->at = at;
        return 1;
    }
    return found;
}

// an order moved to where its level is: the place is its last three numbers, a walk's its last two
static void play_moved(char* order, size_t size, const char* words, float3 at) {
    char head[64];
    float3 to;
    const char* from = words + strlen(words);
    const int numbers = strncmp(words, "walk ", 5) ? 3 : 2;
    for (int i = 0; i < numbers; i++) {
        while (from > words && from[-1] == ' ') {
            from--;
        }
        while (from > words && from[-1] != ' ') {
            from--;
        }
    }
    const int read = numbers == 3 ? sscanf(from, "%f %f %f", &to.x, &to.y, &to.z) : sscanf(from, "%f %f", &to.x, &to.z);
    if (read != numbers) {
        snprintf(order, size, "%s", words);
        return;
    }
    snprintf(head, sizeof(head), "%.*s", (int) (from - words), words);
    if (numbers == 3) {
        snprintf(order, size, "%s%.2f %.2f %.2f", head, to.x + at.x, to.y + at.y, to.z + at.z);
    } else {
        snprintf(order, size, "%s%.2f %.2f", head, to.x + at.x, to.z + at.z);
    }
}

// both told a part's orders. They don't stay at the end of one with more after it
static byte play_reads(ecs* world, const play_piece* part, byte last) {
    FILE* file = play_open(part->name);
    if (!file) {
        return 0;
    }
    char line[256], order[64];
    byte fits = 1;
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n#")] = 0;
        const char* words = strchr(line, ' ');
        if (!words || (!last && !strcmp(words, " stay"))) {
            continue;
        }
        play_moved(order, sizeof(order), words + 1, part->at);
        zox_each_begin(Pal);
            friend_mind* f = friend_mind_of(world, e);
            if (line[0] == 'a' + f->which || !strncmp(line, "both ", 5)) {
                fits &= friend_told(f, order);
            }
        zox_each_end();
    }
    fclose(file);
    if (!fits) {
        zox_loge("[play] [%s] has over [%i] orders for one", part->name, friend_orders_most);
    }
    return fits;
}

// is a level's every last plate on
static byte play_solved(ecs* world) {
    int all = 0, on = 0;
    zox_each_begin(SwitchAll);
        all++;
        on += zox_has(e, SwitchOn);
    zox_each_end();
    return all && on == all;
}

// has one been given an order that couldn't be done
static byte play_failed(ecs* world) {
    byte failed = 0;
    zox_each_begin(PalFailed);
        failed |= zox_valid(e);
    zox_each_end();
    return failed;
}

// how many are there to play it, done with their orders or not
static int play_robots(ecs* world, byte* idle) {
    int count = 0;
    *idle = 1;
    zox_each_begin(Pal);
        count++;
        *idle &= !zox_get(e, PalOrders)->value.count;
    zox_each_end();
    return count;
}

static byte play_travels(ecs* world) {
    byte travels = 0;
    zox_each_begin(TravelsTo);
        travels |= zox_valid(e);
    zox_each_end();
    return travels;
}

// its next part's orders, if it has one
static byte play_next(ecs* world, int at) {
    play_piece part, after;
    int index = at, next = at + 1;
    if (!play_part(zoles_level, float3_zero, &index, &part)) {
        return 0;
    }
    const byte last = !play_part(zoles_level, float3_zero, &next, &after);
    if (at || !last) {
        zox_log("[play] part [%i], [%s]", at + 1, part.name);
    }
    return play_reads(world, &part, last);
}

void play_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(PlayState);
    zox_sys_out(PlayBegan);
    zox_sys_out(PlayPart);
    zox_sys_out(PlayIdle);
    for (int i = 0; i < it->count; i++) {
        zox_sys_o(PlayState, state);
        zox_sys_o(PlayBegan, began);
        zox_sys_o(PlayPart, part);
        zox_sys_o(PlayIdle, idles);
        byte idle;
        const int robots = play_robots(world, &idle);
        const byte travels = play_travels(world);
        const double now = zox_current_time, takes = now - began->value;
        idles->value = idle && !travels ? idles->value : now;       // since when they've had nothing to do
        if (state->value == play_waits) {
            if (robots < 2) {
                began->value = now;
            } else if (takes > play_settles) {          // their bodies are made meanwhile
                state->value = play_next(world, 0) ? play_goes : play_fails;
                zox_log("[play] goes");
                began->value = idles->value = now;
            }
        } else if (state->value == play_goes) {
            int index = part->value + 1;
            play_piece after;
            const byte last = !play_part(zoles_level, float3_zero, &index, &after);
            // the last one's end is every last plate on, or the way out of it taken
            const byte solved = last && (play_solved(world) || (travels && takes > play_settles));
            if (!last && !travels && now - idles->value > play_rests && !play_failed(world)) {
                state->value = play_next(world, ++part->value) ? play_goes : play_fails;
                idles->value = now;
                continue;
            }
            const byte late = takes > play_most * (part->value + 1) || (last && idle && !travels && now - idles->value > play_settles);
            if (solved || late || play_failed(world)) {
                state->value = solved ? play_solves : play_fails;
                zox_log("[play] [%s] %s in [%.0f] seconds", zoles_level, solved ? "solved" : late ? "not solved, all done" : "failed", takes);
            }
        }
    }
    zox_sys_on_end();
} zoxd_system(play_system);

static void spawn_play(ecs* world) {
    const entity e = zox_new();
    zox_setv(e, PlayState, play_waits);
    zox_setv(e, PlayBegan, 0);
    zox_setv(e, PlayPart, 0);
    zox_setv(e, PlayIdle, 0);
}
