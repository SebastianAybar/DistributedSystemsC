#ifndef RESTROOMMAN_H
#define RESTROOMMAN_H

#include <stdbool.h>
#include <stdint.h>

/* @brief Main URL: initialized once */
extern char base_url[1024];
extern int base_url_len;

#ifdef EBUG
#define debug(x) do { printf x ; fflush(stdout);  } while (0)
#else
#define debug(x)
#endif

/** Max string length for a client and message id */
#define RESTROOMMAN_MAX_NAME (32U)

/**
 * @ingroup libfuncs
 * @brief Initialize the restroomman client
 *
 * @param[in] hostname The hostname of the server
 */
void restroomman_init(char *hostname);

/**
 * @ingroup libfuncs
 * @brief Terminate the restroomman client and free all resources
 */
void restroomman_terminate(void);


#endif /* RESTROOMMAN_H */
