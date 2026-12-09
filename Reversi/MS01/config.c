#include "sysprakClient.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static char *trim(char *str)
{
    while (isspace((unsigned char)*str))
        str++;

    char *end = str + strlen(str);
    while (end > str && isspace((unsigned char)end[-1]))
        end--;

    *end = '\0';
    return str;
}

int loadClientConfig(const char *filename, ClientConfig *config)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
        return -1;

    char line[512];

    int hostnameFound = 0;
    int portFound = 0;
    int gameKindFound = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        char *separator = strchr(line, '=');

        if (separator == NULL)
            continue;

        *separator = '\0';

        char *key = trim(line);
        char *value = trim(separator + 1);

        if (strcmp(key, "Hostname") == 0) {
            snprintf(config->hostname, sizeof(config->hostname), "%s", value);
            hostnameFound = 1;
        }
        else if (strcmp(key, "PortNumber") == 0) {
            char *end;
            unsigned long port = strtoul(value, &end, 10);

            if (*value == '\0' || *trim(end) != '\0' ||
                port == 0 || port > 65535) {
                fclose(file);
                return -1;
            }

            config->portNumber = (uint16_t)port;
            portFound = 1;
        }
        else if (strcmp(key, "GameKindName") == 0) {
            snprintf(config->gameKindName,
                     sizeof(config->gameKindName), "%s", value);
            gameKindFound = 1;
        }
    }

    if (!hostnameFound || !portFound || !gameKindFound) {
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0;
}