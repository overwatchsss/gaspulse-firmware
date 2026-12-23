#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define EEPROM_BLOCK_SIZE 4096
#include "ota_validation.h"
#include "counter_control_policy.h"

static int failures;

#define CHECK(condition) do { \
    if (!(condition)) { \
        printf("FAIL line %d: %s\n", __LINE__, #condition); \
        failures++; \
    } \
} while (0)

static void test_frames(void)
{
    uint8_t clear_frame[6] = {CMD_IAP_CLEAR_COUNTER, 0, 0, 0, 0xA5, 0x5A};
    uint8_t pause_frame[6] = {CMD_IAP_SET_COUNTING, 0, COUNTING_ACTION_PAUSE, 0, 0xA5, 0x5A};
    uint8_t toggle_frame[6] = {CMD_IAP_SET_COUNTING, 0, COUNTING_ACTION_TOGGLE, 0, 0xA5, 0x5A};
    uint8_t status_frame[6] = {CMD_IAP_GET_STATUS, 0, 0, 0, 0xA5, 0x5A};
    uint8_t decrement_frame[6] = {CMD_IAP_DECREMENT_COUNTER, 0, 0, 0, 0xA5, 0x5A};
    uint8_t bad[6];

    CHECK(CounterControlCommandValid(clear_frame, 6));
    CHECK(CounterControlCommandValid(pause_frame, 6));
    CHECK(CounterControlCommandValid(toggle_frame, 6));
    CHECK(CounterControlCommandValid(status_frame, 6));
    CHECK(CounterControlCommandValid(decrement_frame, 6));

    /* OTA-mode frame validation accepts the same six-byte commands. */
    CHECK(OTA_CommandFrameValid(CMD_IAP_CLEAR_COUNTER, 6, 0));
    CHECK(OTA_CommandFrameValid(CMD_IAP_SET_COUNTING, 6, 0));
    CHECK(OTA_CommandFrameValid(CMD_IAP_GET_STATUS, 6, 0));
    CHECK(OTA_CommandFrameValid(CMD_IAP_DECREMENT_COUNTER, 6, 0));
    CHECK(!OTA_CommandFrameValid(CMD_IAP_CLEAR_COUNTER, 2, 0));
    CHECK(!OTA_CommandFrameValid(CMD_IAP_SET_COUNTING, 8, 0));
    CHECK(!OTA_CommandFrameValid(CMD_IAP_GET_STATUS, 6, 1));

    /* wrong magic, length, arg and reserved byte are rejected */
    memcpy(bad, clear_frame, 6);
    bad[5] = 0x5B;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, pause_frame, 6);
    bad[4] = 0x00;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, pause_frame, 6);
    bad[1] = 1;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, pause_frame, 6);
    bad[2] = 3;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, pause_frame, 6);
    bad[3] = 1;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, clear_frame, 6);
    bad[2] = 1;
    CHECK(!CounterControlCommandValid(bad, 6));

    memcpy(bad, decrement_frame, 6);
    bad[2] = 1;
    CHECK(!CounterControlCommandValid(bad, 6));

    CHECK(!CounterControlCommandValid(pause_frame, 5));
    CHECK(!CounterControlCommandValid(pause_frame, 7));
    CHECK(!CounterControlCommandValid(0, 6));

    memcpy(bad, pause_frame, 6);
    bad[0] = CMD_IAP_ENTER_OTA;
    CHECK(!CounterControlCommandValid(bad, 6));
    bad[0] = CMD_IAP_SET_THRESHOLD;
    CHECK(!CounterControlCommandValid(bad, 6));
    bad[0] = CMD_IAP_PROM;
    CHECK(!CounterControlCommandValid(bad, 6));
}

static void test_actions(void)
{
    CHECK(CounterNextPaused(0, COUNTING_ACTION_RUN) == 0);
    CHECK(CounterNextPaused(1, COUNTING_ACTION_RUN) == 0);
    CHECK(CounterNextPaused(0, COUNTING_ACTION_PAUSE) == 1);
    CHECK(CounterNextPaused(1, COUNTING_ACTION_PAUSE) == 1);
    CHECK(CounterNextPaused(0, COUNTING_ACTION_TOGGLE) == 1);
    CHECK(CounterNextPaused(1, COUNTING_ACTION_TOGGLE) == 0);

    CHECK(CounterStatusFlags(0) == 0);
    CHECK(CounterStatusFlags(1) == 0x01);
    CHECK(CounterCountingAllowed(0) == 1);
    CHECK(CounterCountingAllowed(1) == 0);
}

int main(void)
{
    test_frames();
    test_actions();
    if (failures) {
        printf("%d counter control policy checks failed\n", failures);
        return 1;
    }
    puts("Counter control policy checks passed");
    return 0;
}
