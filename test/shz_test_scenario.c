#include "shz_test_scenario.h"

// Each suite with its place in the scenario's order. SHZ_TEST_FIRST and SHZ_TEST_LAST, when given, run only the
// suites from FIRST to LAST: the Saturn's 1 MB of high work RAM can't hold every suite, libGimbal and cglm in one
// program (test/CMakeLists.txt makes a disc per suite there). The place is a constant, so the compiler drops the
// suites outside the range and the linker the code only they call.
#ifdef SHZ_TEST_FIRST
#   define SHZ_TESTS_ENQUEUE_(place, type)                                         \
        do {                                                                       \
            if((place) >= SHZ_TEST_FIRST && (place) <= SHZ_TEST_LAST)              \
                GblTestScenario_enqueueSuite(scenario, GblTestSuite_create(type)); \
        } while(0)
#else
#   define SHZ_TESTS_ENQUEUE_(place, type) \
        GblTestScenario_enqueueSuite(scenario, GblTestSuite_create(type))
#endif

static GBL_RESULT shz_test_scenario_constructed_(GblObject* pSelf) {
    GBL_CTX_BEGIN(NULL);

    GBL_VCALL_DEFAULT(GblObject, pFnConstructed, pSelf);

    GblObject_setName(pSelf, "SH4ZAM");

    GblTestScenario* scenario = GBL_TEST_SCENARIO(pSelf);

    GblContext_setLogFilter(GBL_CONTEXT(scenario), GBL_LOG_LEVEL_INFO    |
                                                   GBL_LOG_LEVEL_WARNING |
                                                   GBL_LOG_LEVEL_ERROR);

    GblTestScenario_registerResultGroup(scenario, SHZ_BENCHMARK_RESULT_GROUP,
                                                  SHZ_BENCHMARK_RESULT_TYPE);

    SHZ_TESTS_ENQUEUE_(0, SHZ_SCALAR_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(1, SHZ_TRIG_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(2, SHZ_VECTOR_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(3, SHZ_QUAT_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(4, SHZ_XMTRX_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(5, SHZ_MATRIX_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(6, SHZ_MEM_TEST_SUITE_TYPE);
    SHZ_TESTS_ENQUEUE_(7, SHZ_COMPLEX_TEST_SUITE_TYPE);

    GBL_CTX_END();
}

static GBL_RESULT shz_test_scenario_class_init_(GblClass* pClass, const void* pData) {
    GBL_UNUSED(pData);
    GBL_OBJECT_CLASS(pClass)->pFnConstructed = shz_test_scenario_constructed_;
    return GBL_RESULT_SUCCESS;
}

GBL_EXPORT GblType shz_test_scenario_type(void) {
    static GblType type = GBL_INVALID_TYPE;
    static const GblTypeInfo info = {
        .pFnClassInit = shz_test_scenario_class_init_,
        .classSize    = sizeof(shz_test_scenarioClass),
        .instanceSize = sizeof(shz_test_scenario)
    };

    if(type == GBL_INVALID_TYPE) {
        type = GblType_register(GblQuark_internStatic("shz_test_scenario"),
                               GBL_TEST_SCENARIO_TYPE,
                               &info,
                               GBL_TYPE_FLAG_TYPEINFO_STATIC);
    }

    return type;
}
