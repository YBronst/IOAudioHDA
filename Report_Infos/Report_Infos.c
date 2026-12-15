//
//  Report_Infos.c - IOAudioHDA
//  Runs the Report_Infos.sh script built into this binary (see build.tool).
//
//  Copyright (c) 2026 chris1111. All rights reserved.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "Report_Infos_script.h"   // Report_Infos_sh[], Report_Infos_sh_len (xxd -i)

int main(int argc, char *argv[]) {
    char *script = malloc(Report_Infos_sh_len + 1);
    char **args = calloc((size_t)argc + 4, sizeof(char *));
    if (!script || !args) return 1;
    memcpy(script, Report_Infos_sh, Report_Infos_sh_len);
    script[Report_Infos_sh_len] = 0;

    args[0] = "bash";
    args[1] = "-c";
    args[2] = script;
    args[3] = "Report_Infos";
    for (int i = 1; i < argc; i++) args[3 + i] = argv[i];
    execv("/bin/bash", args);
    perror("Report_Infos: /bin/bash");
    return 1;
}
