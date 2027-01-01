// What's been done, a realm's: its chambers and whether its robots have their guns. Both are Saved, on an entity of their own whose journal is
//  progress.journal in the realm's folder: a change is written by itself (the engine's doc/modules/saves.md)
//  - a realm with no folder (--play, --level) has it too, and it's gone with it

static entity zoles_progress(ecs* world, entity realm) {
    return zox_get_link(world, realm, ProgressLink);
}

static entity spawn_progress(ecs* world, entity realm, byte guns) {
    const entity e = zox_new();
    zox_add(e, Saver);
    zox_setv(e, ChambersDone, 0);
    if (guns) {
        zox_add(e, GunsFound);
    }
    zox_link(world, e, RealmLink, realm);       // leaving a game waits for its save by it
    zox_link(world, realm, ProgressLink, e);
    return e;
}

// a realm has its folder now: what was done in it before, or a journal begun
static void progress_keeps(ecs* world, entity realm) {
    const entity old = zoles_progress(world, realm);
    const char* folder = zox_get(realm, FolderPath)->value;
    if (!folder[0] || !zox_valid(old) || zox_has(old, SaveJournal)) {
        return;
    }
    char* path = join_path(folder, "progress.journal");
    FILE* file = fopen(path, "rb");
    if (file) {
        fclose(file);
        const entity e = save_journal_load(world, path);
        if (zox_valid(e)) {
            zox_link(world, e, RealmLink, realm);
            zox_link(world, realm, ProgressLink, e);
            zox_delete(old);
            zox_log("[zoles] chambers done [%i]", zox_getv(e, ChambersDone));
        } else {
            zox_loge("[zoles] [%s] didn't load, it's kept and this game isn't saved", path);
        }
    } else if (!assign_entity_id(world, old) || !save_journal_bind(world, old, path)) {
        zox_loge("[zoles] [%s] couldn't be begun, this game isn't saved", path);
    }
    free(path);
}

// a journal needs a world that can be written to, so it's immediate: off, with no merge, till a realm has its folder
void progress_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world2();
    zox_disable(it->system);
    entity_array_d* realms = zox_each_collect(world, zox_id(Realm));
    for (size_t i = 0; i < realms->size; i++) {
        progress_keeps(world, realms->data[i]);
    }
    dispose_entity_array_d(realms);
    zox_sys_on_end();
} zoxd_system(progress_system);

static void progress_asked(iter* it) {
    zox_sys_world();
    zox_enable(zox_id(progress_system));
}

static void progress_goes(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity e = zoles_progress(world, it->entities[i]);
        if (zox_valid(e)) {
            zox_delete(e);
        }
    }
}

// what's been done, told to the level they're in now: a hub's doors and lights go by it
static void zoles_tells_done(ecs* world, entity realm) {
    const entity progress = zoles_progress(world, realm);
    if (!zox_valid(progress)) {
        return;
    }
    for (int i = 0; i < zoles_chambers_count; i++) {
        char words[16];
        snprintf(words, sizeof(words), "done %i", i + 1);
        level_tell(world, words, zox_getv(progress, ChambersDone) >> i & 1);
    }
}
