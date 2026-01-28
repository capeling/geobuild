#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#define FLAG_IMPLEMENTATION
#include "./flag.h"

#define VERSION "v0.1.2"

static const char *program_name = "";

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

static const char *configure_project(const char *type, const char *bindings_path) {
    const char *toolchain_file = "/home/$USER/.local/share/Geode/cross-tools/clang-msvc-sdk/clang-msvc.cmake";
    const char *host_arch = "x86_64";
    const char *splat_dir = "/home/$USER/.local/share/Geode/cross-tools/splat";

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
        splat_dir, host_arch, toolchain_file, type, bindings_path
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

    flag_bool_var(&help, "help", false, "Print this help message");
    flag_bool_var(&ver, "version", false, "Print the version");
    flag_bool_var(&build, "build", false, "Builds the project");
    flag_bool_var(&configure, "configure", false, "Configures the project");
    flag_str_var(&build_type, "type", "RelWithDebInfo", "Build type");
    flag_str_var(&bindings_path, "bpath", "", "Bindings path");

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

    if (help) {
        usage(stdout);
        exit(0);
    } else if (ver) {
        fprintf(stdout, "geobuild version %s\n", VERSION);
        exit(0);
    }

    if (configure)
        run_command_and_wait(configure_project(build_type, bindings_path));

    if (build)
        run_command_and_wait(build_project(build_type));

    return 0;
}
