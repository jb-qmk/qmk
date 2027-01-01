// Temporary manual test of counter_store.c on the real EEPROM. Every press of COUNTER_STORE_TEST reads the counters from
// the EEPROM, increments some of them, flushes them, and reads them from the EEPROM again. Values printed as "stored"
// after the keyboard was unplugged must be the ones printed as "read back" before.

#include "counter_store_test.h"
#include "counter_store.h"
#include "eeprom.h"
#include "nvm_eeprom_eeconfig_internal.h"
#include "print.h"

// The end of the EEPROM, which nothing else uses.
#define STORAGE_ADDRESS (TOTAL_EEPROM_BYTE_COUNT - COUNTER_STORE_SIZE)

_Static_assert(STORAGE_ADDRESS >= EECONFIG_SIZE, "The counters would overwrite the settings");
_Static_assert(STORAGE_ADDRESS % COUNTER_STORE_PAGE_SIZE == 0, "A counter store page must be one EEPROM page");

#define TEST_OWNER_ID 0x7E57

typedef struct {
    uint8_t counter;
    uint8_t increments;
} tested_counter_t;

// Different numbers of increments, in the first, a middle and the last page of counters.
static const tested_counter_t tested_counters[] = {{0, 1}, {1, 2}, {64, 3}, {COUNTER_STORE_COUNTER_COUNT - 1, 4}};

static void* page_address(uint8_t page) {
    return (void*)(uintptr_t)(STORAGE_ADDRESS + page * COUNTER_STORE_PAGE_SIZE);
}

void counter_storage_read_page(uint8_t page, void* data) {
    eeprom_read_block(data, page_address(page), COUNTER_STORE_PAGE_SIZE);
}

void counter_storage_write_page(uint8_t page, const void* data) {
    eeprom_write_block(data, page_address(page), COUNTER_STORE_PAGE_SIZE);
}

static void print_counters(const char* label) {
    dprintf("counter_store %s:", label);
    for (uint8_t i = 0; i < ARRAY_SIZE(tested_counters); ++i)
        dprintf(" [%u]=%u", tested_counters[i].counter, counter_store_read(tested_counters[i].counter));
    dprintf("\n");
}

static void run_test(void) {
    counter_store_init(TEST_OWNER_ID);
    print_counters("stored");

    uint16_t expected[ARRAY_SIZE(tested_counters)];
    for (uint8_t i = 0; i < ARRAY_SIZE(tested_counters); ++i) {
        for (uint8_t n = 0; n < tested_counters[i].increments; ++n)
            counter_store_increment(tested_counters[i].counter);
        expected[i] = counter_store_read(tested_counters[i].counter);
    }

    const uint32_t flush_started_at = timer_read32();
    counter_store_flush();
    const uint32_t flush_ms = timer_elapsed32(flush_started_at);
    const bool write_failed = counter_store_has_failed();

    counter_store_init(TEST_OWNER_ID);
    print_counters("read back");

    bool all_match = true;
    for (uint8_t i = 0; i < ARRAY_SIZE(tested_counters); ++i)
        all_match = all_match && counter_store_read(tested_counters[i].counter) == expected[i];
    dprintf("counter_store %s, flush took %lu ms%s\n", all_match ? "OK" : "MISMATCH", (unsigned long)flush_ms, write_failed ? ", WRITE FAILED" : "");
}

bool process_record_counter_store_test(uint16_t keycode, keyrecord_t* record) {
    if (keycode != COUNTER_STORE_TEST)
        return true;
    if (record->event.pressed)
        run_test();
    return false;
}
