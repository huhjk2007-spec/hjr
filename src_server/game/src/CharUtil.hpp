#pragma once

class CHARACTER;

bool Unmount(CHARACTER *ch);
bool Mount(CHARACTER *ch);
bool IsMountableZone(int map_index, bool isHorse);
