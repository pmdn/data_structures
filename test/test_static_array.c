/**
 * \file            test_static_array.c
 * \brief           Unit tests for static_array
 *
 * Author:          pmdn <pmdn@pmadina.com>
 * Version:         0.1
 */

#include "unity.h"
#include "static_array.h"

void setUp(void) {}
void tearDown(void) {}

// Helper for reducing duplication
static static_array_t make_array(void) {
    static_array_t arr;
    array_create(&arr);
    return arr;
}

void test_static_array_create(void) {
    static_array_t arr = make_array();
    TEST_ASSERT_EQUAL_INT(0, arr.size);
    TEST_ASSERT_EQUAL_INT(10, arr.capacity);
    TEST_ASSERT_EACH_EQUAL_INT(0, arr.data, 10);
}

void test_static_array_append_1_2_3(void) {
    static_array_t arr = make_array();
    array_append(&arr, 1);
    array_append(&arr, 2);
    array_append(&arr, 3);
    TEST_ASSERT_EQUAL_INT(1, arr.data[0]);
    TEST_ASSERT_EQUAL_INT(2, arr.data[1]);
    TEST_ASSERT_EQUAL_INT(3, arr.data[2]);
    TEST_ASSERT_EQUAL_INT(0, arr.data[3]);
    TEST_ASSERT_EQUAL_INT(3, arr.size);
}

void test_static_array_append_until_full(void) {
    static_array_t arr = make_array();
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        array_append(&arr, i);
    }

    TEST_ASSERT_EQUAL_INT(arr.capacity, arr.size);
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        TEST_ASSERT_EQUAL_INT(i, arr.data[i]);
    }
}

void test_static_array_append_overflow(void) {
    static_array_t arr = make_array();
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        array_append(&arr, i);
    }
    int output = array_append(&arr, 100);

    TEST_ASSERT_EQUAL_INT(-1, output);
    TEST_ASSERT_EQUAL_INT(arr.capacity, arr.size);
}

void test_static_array_insert_at_1_ok(void) {
    static_array_t arr = make_array();
    array_append(&arr, 1);
    array_append(&arr, 2);
    array_append(&arr, 3);
    array_insert_at(&arr, 23, 1);
    TEST_ASSERT_EQUAL_INT(1, arr.data[0]);
    TEST_ASSERT_EQUAL_INT(23, arr.data[1]);
    TEST_ASSERT_EQUAL_INT(2, arr.data[2]);
    TEST_ASSERT_EQUAL_INT(3, arr.data[3]);
    TEST_ASSERT_EQUAL_INT(4, arr.size);
}

void test_static_array_insert_at_4_index_too_high(void) {
    static_array_t arr = make_array();
    array_append(&arr, 1);
    array_append(&arr, 2);
    array_append(&arr, 3);
    int output = array_insert_at(&arr, 23, 4);
    TEST_ASSERT_EQUAL_INT(1, arr.data[0]);
    TEST_ASSERT_EQUAL_INT(2, arr.data[1]);
    TEST_ASSERT_EQUAL_INT(3, arr.data[2]);
    TEST_ASSERT_EQUAL_INT(3, arr.size);
    TEST_ASSERT_EQUAL_INT(-1, output);
}

void test_static_array_insert_at_4_size_8_ok(void) {
    static_array_t arr = make_array();
    for (size_t i = 0; i < ARRAY_MAX_SIZE-1; i++) {
        array_append(&arr, i);
    }

    int output = array_insert_at(&arr, 23, 4);
    TEST_ASSERT_EQUAL_INT(23, arr.data[4]);
    TEST_ASSERT_EQUAL_INT(8, arr.data[9]);
    TEST_ASSERT_EQUAL_INT(10, arr.size);
    TEST_ASSERT_EQUAL_INT(0, output);
}

void test_static_array_insert_at_4_size_9_full(void) {
    static_array_t arr = make_array();
    for (size_t i = 0; i < ARRAY_MAX_SIZE; i++) {
        array_append(&arr, i);
    }

    int output = array_insert_at(&arr, 23, 4);
    TEST_ASSERT_EQUAL_INT(4, arr.data[4]);
    TEST_ASSERT_EQUAL_INT(-1, output);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_static_array_create);
    RUN_TEST(test_static_array_append_1_2_3);
    RUN_TEST(test_static_array_append_until_full);
    RUN_TEST(test_static_array_append_overflow);
    RUN_TEST(test_static_array_insert_at_1_ok);
    RUN_TEST(test_static_array_insert_at_4_index_too_high);
    RUN_TEST(test_static_array_insert_at_4_size_8_ok);
    RUN_TEST(test_static_array_insert_at_4_size_9_full);
    return UNITY_END();
}
