#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#include <assert.h>

// #include "roomman.h"
// #include "roommandef.h"

#include "roomman.h"
#include "roommandef.h"
/**
 * @brief Print usage information
 */
static void rtfm(char* argv[])
{
	printf("Usage: %s {<Option>} <param1> {<param2>}\n", argv[0]);
	printf("Function: Room management\n");
	printf("Options:\n");
	printf("     -l {<building>}                     - show current list of roomnos\n");
	printf("     -n <building> <roomno> [<capacity>] - add new room\n");
	printf("     -c <building> <roomno> <capacity>   - update the capacity of the room\n");
	printf("     -t <building> <roomno>              - toggle room reservation\n");
	printf("     -r <building> <roomno> <duration>   - prolong room reservation\n");
	printf("     -d <building> <roomno>              - delete a room\n");

    exit(EXIT_FAILURE);
}



void roomman_list_all() {
    int fd;
    int ret;
    roomman_t rm;

    fd = open(DATAFILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening room database");
        return;
    }

    printf("%-15s %-10s %-10s %-10s %-10s\n", "Building", "Room", "Capacity", "Reserved", "Reserved Until");
    printf("-----------------------------------------------------\n");

    while ((ret = read(fd, &rm, sizeof(rm))) == sizeof(rm)) {
		uint32_t remaining_min = 0;
		if (rm.reserved_for > 0) {			
			time_t time_now = time(NULL);
			time_t time_end = rm.reservation_start + rm.reserved_for;
			remaining_min = (time_end - time_now) / 60;
		}
        printf("%-15s %-10s %-10d %-10s %-10d\n", 
			   rm.building, 
			   rm.name, 
			   rm.capacity, 
			   rm.reserved_for ? "Yes" : "No",
			   remaining_min);
    }



    close(fd);
}

void roomman_list_filtered(const char* building_filter) {
    int fd;
    ssize_t ret;
    roomman_t rm;

    fd = open(DATAFILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening room database");
        return;
    }

    printf("%-15s %-10s %-10s %-10s\n", "Building", "Room", "Capacity", "Reserved");
    printf("-----------------------------------------------------\n");

    while ((ret = read(fd, &rm, sizeof(rm))) == sizeof(rm)) {
        if (building_filter == NULL || strcmp(rm.building, building_filter) == 0) {
            printf("%-15s %-10s %-10d %-10s\n", 
                   rm.building, 
                   rm.name, 
                   rm.capacity, 
                   rm.reserved_for ? "Yes" : "No");
        }
    }

	if (ret > 0 && ret < (ssize_t) sizeof(rm)) {
        fprintf(stderr, "Warnung: Datenbank beschädigt (ungültige Eintragsgröße)\n");
		// return ROOMMAN_ERR_CORRUPT;
    }

    close(fd);
}


/**
 * @brief Main program
 */
int main(int argc, char* argv[])
{
	roomman_init(false, 10);
	// roomman_id_t rid = roomman_create_room("BCN", "101", 20);
	// roomman_delete_room(rid);

	// Wenn -l 
	if (argc < 2) {
        rtfm(argv);
    }

	// printf("argc: %d, argv[1]: %s\n", argc, argv[1]);


	// Für 2 Argumente
	// -----------  1. ./bookmyroom -l   -----------
	if (argc == 2) {
		if (strcmp(argv[1], "-l") == 0) {
			roomman_list_all();
			return ROOMMAN_SUCCESS;
		} else if (strcmp(argv[1], "-z") == 0) {
			roomman_init(true, 10);
		} else {
			rtfm(argv);
		}
	}

	// Für genau 3 Argumente
	if (argc == 3) {
		// -----------   2. ./bookmyroom -l BCN   ------------
		if (strcmp(argv[1], "-l") == 0) {
			if (strlen(argv[2]) <= ROOMMAN_MAX_NAME) {
				roomman_list_filtered(argv[2]);
				return ROOMMAN_SUCCESS;
			} else {
				fprintf(stderr, "Fehler: Gebäude- oder Raumname zu lang.\n");
				return ROOMMAN_ERR_NAMETOOLONG;
			}
		} else {
			rtfm(argv);
		}
	}

	// Für 4 Argumente
	if (argc == 4) {
		// ----------  3. ./bookmyroom -n BCN 321   -------------
		if (strcmp(argv[1], "-n") == 0) {
			char *endptr;
			roomman_id_t rid = roomman_create_room(argv[2], argv[3], strtoul(argv[4], &endptr, ROOMMAN_DEFAULT_CAPACITY));
			if (rid <= 0) {
    			fprintf(stderr, "Fehler beim Anlegen des Raums: %s\n", rid == ROOMMAN_ERR_DUPLICATE ? "Raum existiert bereits" : "Datenbankfehler");
				if (rid == ROOMMAN_ERR_DUPLICATE) {
					return ROOMMAN_ERR_DUPLICATE;
				} else {
					return ROOMMAN_ERR_STORE;  // Allgemeiner Datenbankfehler
				}
			}
		}

		// ----------  8. ./bookmyroom -d ”Gebaeude 1” 234   -------------------
		else if (strcmp(argv[1], "-d") == 0) {
			roomman_id_t rid = roomman_lookup(argv[2], argv[3]);
			if (rid <= 0) {
				fprintf(stderr, "Raum nicht gefunden: %s %s\n", argv[2], argv[3]);
				return ROOMMAN_ERR_INVALID_ROOM;
			}
			roomman_delete_room(rid);
		}

		// ---------   6. ./bookmyroom -t ”Gebaeude 1” 234  -----------
		else if (strcmp(argv[1], "-t") == 0) {
			roomman_id_t rid = roomman_lookup(argv[2], argv[3]);
			if (rid <= 0) {
				fprintf(stderr, "Raum nicht gefunden: %s %s\n", argv[2], argv[3]);
				return ROOMMAN_ERR_INVALID_ROOM;
			}
			uint32_t reserved_for;
			roomman_result_t result = roomman_readentry(rid, NULL, NULL, NULL, &reserved_for);
			if (result != ROOMMAN_SUCCESS) {
				fprintf(stderr, "Fehler beim Lesen der Raumdaten\n");
				return ROOMMAN_ERR_FATAL;
			}
			// Reservierungsstatus toggeln
			if (reserved_for > 0) {
				// Raum ist reserviert -> freigeben
				if (roomman_update(rid, 0, 0) != ROOMMAN_SUCCESS) {
					fprintf(stderr, "Fehler beim Aktualisieren der Reservierung\n");
					return ROOMMAN_ERR_FATAL;
				}
			} else {
				// Raum ist frei -> reservieren mit Standarddauer (60 Minuten)
				if (roomman_update(rid, 0, 60) != ROOMMAN_SUCCESS) {
					fprintf(stderr, "Fehler beim Aktualisieren der Reservierung\n");
					return ROOMMAN_ERR_FATAL;
				}
			}

		} else {
			rtfm(argv);
		}
	}

	// Für 5 Argumente
	if (argc == 5) {

		// --------  4. ./bookmyroom -n ”Gebaeude 1” 234 32   ------------
		if (strcmp(argv[1], "-n") == 0) {
			char *endptr;
			roomman_id_t rid = roomman_create_room(argv[2], argv[3], strtoul(argv[4], &endptr, 10));
			if (rid <= 0) {
				fprintf(stderr, "Fehler beim Anlegen des Raums: %s\n", rid == ROOMMAN_ERR_DUPLICATE ? "Raum existiert bereits" : "Datenbankfehler");
			}
		}

		// ---------   5. ./bookmyroom -c BCN 321 40   ----------------
		else if (strcmp(argv[1], "-c") == 0) {
			roomman_id_t rid = roomman_lookup(argv[2], argv[3]);
			if (rid <= 0) {
				fprintf(stderr, "Raum nicht gefunden: %s %s\n", argv[2], argv[3]);
				return ROOMMAN_ERR_INVALID_ROOM;
			}
			char *endptr;
			if (roomman_update(rid, strtoul(argv[4], &endptr, 10), 0) != ROOMMAN_SUCCESS) {
				fprintf(stderr, "Fehler beim Aktualisieren der Reservierung\n");
				return ROOMMAN_ERR_FATAL;
			}
		}

		// ---------   7. ./bookmyroom -r ”Gebaeude 1” 234 120   ----------------
		else if (strcmp(argv[1], "-r") == 0) {
			roomman_id_t rid = roomman_lookup(argv[2], argv[3]);
    		if (rid <= 0) {
        		fprintf(stderr, "Raum nicht gefunden: %s %s\n", argv[2], argv[3]);
        		return ROOMMAN_ERR_INVALID_ROOM;
    		}

			// neue Dauer einlesen
			char *endptr;
    		uint32_t duration = strtoul(argv[4], &endptr, 10);
			if (*endptr != '\0' || duration == 0) {
				fprintf(stderr, "Ungültige Dauer: %s\n", argv[4]);
				return 1;
			}

			// aktuelle Reservierungsdaten lesen
			uint32_t current_reserved;
    		roomman_result_t result = roomman_readentry(rid, NULL, NULL, NULL, &current_reserved);
    		if (result != ROOMMAN_SUCCESS) {
        		fprintf(stderr, "Fehler beim Lesen der Raumdaten\n");
        		return ROOMMAN_ERR_FATAL;
    		}

			// Prolong
			if (current_reserved > 0) {
				// Bereits reserviert: Verlängere die bestehende Reservierung
				if (roomman_update(rid, 0, current_reserved + duration) != ROOMMAN_SUCCESS) {
					fprintf(stderr, "Fehler beim Aktualisieren der Reservierung\n");
					return ROOMMAN_ERR_FATAL;
				}
			} else {
				// Nicht reserviert: Neue Reservierung anlegen
				if (roomman_update(rid, 0, duration) != ROOMMAN_SUCCESS) {
					fprintf(stderr, "Fehler beim Aktualisieren der Reservierung\n");
					return ROOMMAN_ERR_FATAL;
				}
			}
			
		} else {
			rtfm(argv);
		}

	}

    return ROOMMAN_SUCCESS;
}

