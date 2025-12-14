#include <stdio.h>
#include "active/event.h"

// --- Application Signals ---
enum {
    SIG_TICK = 1, // Start custom signals at 1
    SIG_BUTTON,
    SIG_BATTERY
};

// --- DERIVED EVENTS ---

// 1. A specialized event with extra data (Payload)
// Python Equivalent: @dataclass class BatLevelEvent(Event): ...
typedef struct {
    Event super;      // <--- INHERITANCE: Must be the first member!
    uint8_t level;    // 0-100%
    uint16_t voltage; // mV
} BatLevelEvent;

// 2. Another simple event
typedef struct {
    Event super;
    uint8_t button_id;
} ButtonEvent;


// --- CONSUMER FUNCTION ---

// This function only knows about the generic 'Event'.
// It uses the 'sig' to figure out how to cast it.
void process_event(const Event *e) {
    switch (e->sig) {
        case SIG_TICK:
            printf("[System] Tick received.\n");
            break;

        case SIG_BATTERY:
            // DOWNCAST: We know sig is BATTERY, so it's safe to cast to BatLevelEvent
            // We use a constant pointer to prevent accidental modification.
            const BatLevelEvent *be = EVENT_CAST(e, BatLevelEvent); 
            printf("[Power] Battery Level: %d%% (%d mV)\n", be->level, be->voltage);
            break;

        case SIG_BUTTON:
            const ButtonEvent *btn = EVENT_CAST(e, ButtonEvent);
            printf("[IO] Button %d pressed.\n", btn->button_id);
            break;

        default:
            printf("[Warn] Unknown signal: %d\n", e->sig);
            break;
    }
}

int main(void) {
    printf("--- Project 2: Active Object Framework (Phase 1) ---\n");

    // Scenario 1: Generic Event (No payload)
    Event tick = { .sig = SIG_TICK };
    process_event(&tick);

    // Scenario 2: Derived Event (With Payload)
    // Note: We initialize 'super' just like any other struct member.
    BatLevelEvent bat = { 
        .super = { .sig = SIG_BATTERY }, 
        .level = 85, 
        .voltage = 4100 
    };
    
    // UPCAST: passing &bat (BatLevelEvent*) where (Event*) is expected.
    // This is legal in C because the address of 'bat' is identical 
    // to the address of 'bat.super'.
    process_event((Event *)&bat);

    return 0;
}
