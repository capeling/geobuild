#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#define FLAG_IMPLEMENTATION
#include "./flag.h"
#include "./config.h"

#define VERSION "v0.2.0"

static const char *program_name = "";
static config_t config;

static void usage(FILE *stream) {
    fprintf(stream, "Usage: %s [<FLAGS>]\n\n", program_name);
    fprintf(stream, "Flags:\n");
    flag_print_options(stream);
}

static void run_command_and_wait(const char *cmd) {
    pid_t cpid;
    if (fork() == 0) {
        system(cmd);
        exit(0);
    } else {
        wait(&cpid);
    }
}

static const char *configure_project(const char *type) {
    char *cmd = "";
    asprintf(
        &cmd,
        " export SPLAT_DIR=%s && export HOST_ARCH=%s && "
        "cmake "
        "-Bbuild "
        "-GNinja "
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=1 "
        "-DCMAKE_TOOLCHAIN_FILE=%s "
        "-DCMAKE_BUILD_TYPE=%s "
        "-DGEODE_BINDINGS_REPO_PATH=%s ",
        config.splat_dir, config.host_arch, config.toolchain_file, type, config.bindings_path 
    );

    return cmd;
}

static const char *build_project(const char *type) {
    char *cmd = "";
    asprintf(&cmd, "cmake --build build --config %s", type);

    return cmd;
}

int main(int argc, char **argv) {

    program_name = argv[0];

    bool ver = false;
    bool help = false;
    bool build = false;
    bool configure = false;

    char *build_type = NULL;
    char *bindings_path = NULL;

    char *set_toolchain_file = NULL;
    char *set_splat_dir = NULL;
    char *set_bindings_path = NULL;

    flag_bool_var(&help, "help", false, "Print this help message");
    flag_bool_var(&ver, "version", false, "Print the version");
    flag_bool_var(&build, "build", false, "Builds the project");
    flag_bool_var(&configure, "configure", false, "Configures the project");
    flag_str_var(&build_type, "type", "RelWithDebInfo", "Build type");
    flag_str_var(&bindings_path, "bpath", "", "Bindings path");
    
    flag_str_var(&set_toolchain_file, "set-toolchain", "", "Set the toolchain file to use");
    flag_str_var(&set_splat_dir, "set-splat-dir", "", "Set the splat dir to use");
    flag_str_var(&set_bindings_path, "set-bpath", "", "Set the bindings path to use");

    if (argc == 1) {
        usage(stderr);
        exit(1);
    }

    if (!flag_parse(argc, argv)) {
        usage(stderr);
        flag_print_error(stderr);
        exit(1);
    }

    argc = flag_rest_argc();
    argv = flag_rest_argv();

    config = load_config();

    if (help) {
        usage(stdout);
        save_config(&config);
        exit(0);
    } else if (ver) {
        fprintf(stdout, "geobuild version %s\n", VERSION);
        save_config(&config);
        exit(0);
    }

    if (configure)
        run_command_and_wait(configure_project(build_type));

    if (build)
        run_command_and_wait(build_project(build_type));

    save_config(&config);

    return 0;
}
