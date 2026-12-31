zox_tag(ActionGrab);            // a button: picks up what's ahead, or puts it down
zox_tag(PortalGun);             // a robot's skill, one for each of its portals
zoxc_color_rgb(GunBand);        // on a robot's skeleton till it has its gun in its hand: the band's colour on it (sys/gun.c)
zoxc_float3(PalSaw);            // where a pal last saw this
// on a pal, the robot nobody plays (sys/pal.c)
zox_tag(Pal);
zoxc_double(PalThought);        // when it last made up its mind, the engine's time
zoxc_float3(PalWay);            // where it walks to now, on the ground
zoxc_float(PalNear);            // metres off that it's there
zox_tag(PalCrate);              // pal -> the crate it's after
zoxc_byte(PalTries);            // times it's thought of the crate at its hands and not had it in them
zoxc_float(PalStalled);           // seconds it's walked and got nowhere

zox_tag(MenuScene);             // what's behind the main menu, its builds its children

static void zox_components_zoles(ecs* world) {
    zoxd_tag(MenuScene);
    zoxd_tag(ActionGrab);
    zoxd_tag(PortalGun);
    zoxd_color_rgb(GunBand);
    zoxd_float3(PalSaw);
    zoxd_tag(Pal);
    zoxd_double(PalThought);
    zoxd_float3(PalWay);
    zoxd_float(PalNear);
    zoxd_nf_link(PalCrate);
    zoxd_byte(PalTries);
    zoxd_float(PalStalled);
}
