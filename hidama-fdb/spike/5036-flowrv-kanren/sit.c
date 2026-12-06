// The chair's "sit" script: place each of the user's pose cells at the chair's slot, turned by its facing.
// cells: count triples (x, level, z) in half-cube steps; written in place. Returns the count placed.
long sit(long *cells, long count, long slotX, long slotY, long slotZ, long turn) {
	for (long i = 0; i < count; i++) {
		long *cell = cells + 3 * i;
		long x = cell[0], z = cell[2];
		switch (turn & 3) {
			case 1: { long t = x; x = z; z = -t; break; }
			case 2: x = -x; z = -z; break;
			case 3: { long t = x; x = -z; z = t; break; }
			default: break;
		}
		cell[0] = x + slotX;
		cell[1] = cell[1] + slotY;
		cell[2] = z + slotZ;
	}
	return count;
}
