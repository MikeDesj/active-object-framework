#ifndef ACTIVE_EVENT_H
#define ACTIVE_EVENT_H

#include <stdint.h>

/* Signal Type
 * Unique identifier for the type of event (e.g., TIME_TICK, BUTTON_PRESS)
 */
typedef uint16_t Signal;

/* * BASE EVENT STRUCT
 * purely contains the signal.
 * * MENTAL MODEL: This is like the 'object' base class in Python.
 */
typedef struct {
    Signal sig;
    // In advanced frameworks, we might add a reference counter here 
    // for zero-copy buffer management.
} Event;

/* * MACRO HELPER
 * Ensures we strictly cast generic Events to specific Events.
 */
#define EVENT_CAST(ev_ptr_, type_)  ((type_ *)(ev_ptr_))

#endif // ACTIVE_EVENT_H
