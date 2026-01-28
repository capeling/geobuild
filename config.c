#include "config.h"

#define _GNU_SOURCE
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>

#define CONFIG_DIR "%s/.config/geobuild/"
#define CONFIG_FILE "%s/.config/geobuild/config.txt"

config_t load_config(void) {
    config_t ret;

    const char *env = getenv("HOME");
    if (env == NULL) {
        fprintf(stderr, "NO HOME ENV SET\n");
        load_defaults_to_config(&ret);
        return ret;
    }

    char *config_dir;
    asprintf(
        &config_dir,
        CONFIG_FILE,
        env
    );

    FILE *config_file = fopen(config_dir, "r");
    if (config_file == NULL) {
        load_defaults_to_config(&ret);
        return ret;
    }

    char *line = NULL;
    size_t len = 0;
    size_t read_bytes;
    
    while ((read_bytes = getline(&line, &len, config_file)) != 1) {
        printf("%s\n", line);
    }

    fclose(config_file);

    return ret;
}

void load_defaults_to_config(config_t *config) {
    if (config == NULL)
        return;

    config->bindings_path = "";
    config->host_arch = "x86_64";
    config->toolchain_file = "/home/$USER/.local/share/Geode/cross-tools/clang-msvc-sdk/clang-msvc.cmake";
    config->splat_dir = "/home/$USER/.local/share/Geode/cross-tools/splat";
}

void save_config(config_t *config) {
    const char *env = getenv("HOME");
    if (env == NULL) {
        fprintf(stderr, "NO HOME ENV SET\n");
        return;
    }

    char *config_file_path;
    asprintf(
        &config_file_path,
        CONFIG_FILE,
        env
    );

    char *config_file_dir;
    asprintf(
        &config_file_dir,
        CONFIG_DIR,
        env
    );
    mkdir(config_file_dir, S_IRWXU | S_IRWXG | S_IRWXO);

    FILE *config_file = fopen(config_file_path, "w");

    if (config_file == NULL) {
        fprintf(stderr, "Failed to write to config\n");
        return;
    }

    fprintf(config_file, "%s\n", config->bindings_path);
    fprintf(config_file, "%s\n", config->host_arch);
    fprintf(config_file, "%s\n", config->toolchain_file);
    fprintf(config_file, "%s\n", config->splat_dir);

    fclose(config_file);
}
