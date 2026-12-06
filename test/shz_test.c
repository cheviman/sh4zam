#include <sh4zam/shz_sh4zam.h>
#include "shz_test_scenario.h"

#include <assert.h>

int main(int argc, const char* argv[]) {
    assert(SHZ_VERSION == shz_version_linked());

#if SHZ_TARGET == SHZ_SH2
    // Janus (the Saturn's SDK) calls main(void): argc and argv are whatever the registers hold, and the scenario
    // reads argv[0] to argv[argc - 1]. C17 5.1.2.2.1 allows argc 0 with argv[0] a null pointer, so that is what
    // the scenario gets.
    static const char* pNoArgs[] = { NULL };
    argc = 0;
    argv = pNoArgs;
#endif

    return GblTestScenario_exec(GBL_TEST_SCENARIO(GBL_NEW(shz_test_scenario)), argc, argv);
}
