#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include "kcolors.h"
#include "kvariables.h"

void reload() {
	player.isReloading = true;
	player.reloadProgress = 0;
	player.ammo = player.maxAmmo;
}
