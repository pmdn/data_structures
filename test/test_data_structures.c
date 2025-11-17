/**
 * \file            test_data_structures.c
 * \brief           Description
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "unity.h"
#include "data_structures.h"

void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

void test_demo_should_pass(void) {
    TEST_ASSERT_EQUAL(1, 1);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_demo_should_pass);
    return UNITY_END();
}
