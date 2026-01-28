#ifndef __CONFIG_H__
#define __CONFIG_H__

typedef struct {
    const char *bindings_path;
    const char *toolchain_file;
    const char *splat_dir;
    const char *host_arch;
} config_t;

config_t load_config(void);
void load_defaults_to_config(config_t *config);
void save_config(config_t *config);

#endif // __CONFIG_H__
