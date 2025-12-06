#include "oslabs.h"

struct RCB NULLRCB = {0,0,0,0,0};

/* Utility: remove element at index i */
void remove_at(struct RCB request_queue[QUEUEMAX], int *queue_cnt, int idx) {
    for(int j = idx; j < (*queue_cnt)-1; j++){
        request_queue[j] = request_queue[j+1];
    }
    (*queue_cnt)--;
}

/* ============================================================
   ===============   FCFS   ARRIVAL   ==========================
   ============================================================ */
struct RCB handle_request_arrival_fcfs(struct RCB request_queue[QUEUEMAX],
                                       int *queue_cnt,
                                       struct RCB current_request,
                                       struct RCB new_request,
                                       int timestamp) {

    if (current_request.request_id == 0) {
        // Disk is idle -> service new request immediately
        return new_request;
    }

    // otherwise push new request to queue
    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;

    return current_request;
}

/* ============================================================
   ===============   FCFS   COMPLETION   =======================
   ============================================================ */
struct RCB handle_request_completion_fcfs(struct RCB request_queue[QUEUEMAX],
                                          int *queue_cnt) {

    if (*queue_cnt == 0) return NULLRCB;

    int idx = 0;
    int earliest = request_queue[0].arrival_timestamp;

    for (int i = 1; i < *queue_cnt; i++) {
        if (request_queue[i].arrival_timestamp < earliest) {
            earliest = request_queue[i].arrival_timestamp;
            idx = i;
        }
    }

    struct RCB next = request_queue[idx];
    remove_at(request_queue, queue_cnt, idx);

    return next;
}

/* ============================================================
   ===============   SSTF   ARRIVAL   ==========================
   ============================================================ */
struct RCB handle_request_arrival_sstf(struct RCB request_queue[QUEUEMAX],
                                       int *queue_cnt,
                                       struct RCB current_request,
                                       struct RCB new_request,
                                       int timestamp) {

    if (current_request.request_id == 0) {
        // Disk is idle -> service immediately
        return new_request;
    }

    // otherwise push to queue
    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;

    return current_request;
}

/* ============================================================
   ===============   SSTF   COMPLETION   =======================
   ============================================================ */
struct RCB handle_request_completion_sstf(struct RCB request_queue[QUEUEMAX],
                                          int *queue_cnt,
                                          int current_cylinder) {

    if (*queue_cnt == 0) return NULLRCB;

    int idx = 0;
    int best_dist = abs(request_queue[0].cylinder - current_cylinder);
    int best_arr = request_queue[0].arrival_timestamp;

    for (int i = 1; i < *queue_cnt; i++) {
        int d = abs(request_queue[i].cylinder - current_cylinder);
        if (d < best_dist ||
           (d == best_dist && request_queue[i].arrival_timestamp < best_arr)) {
            best_dist = d;
            best_arr = request_queue[i].arrival_timestamp;
            idx = i;
        }
    }

    struct RCB next = request_queue[idx];
    remove_at(request_queue, queue_cnt, idx);

    return next;
}

/* ============================================================
   ===============   LOOK   ARRIVAL   ==========================
   ============================================================ */
struct RCB handle_request_arrival_look(struct RCB request_queue[QUEUEMAX],
                                       int *queue_cnt,
                                       struct RCB current_request,
                                       struct RCB new_request,
                                       int timestamp) {

    if (current_request.request_id == 0) {
        // Disk idle
        return new_request;
    }

    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;

    return current_request;
}

/* ============================================================
   ===============   LOOK   COMPLETION   =======================
   ============================================================ */
struct RCB handle_request_completion_look(struct RCB request_queue[QUEUEMAX],
                                          int *queue_cnt,
                                          int current_cylinder,
                                          int scan_direction) {

    if (*queue_cnt == 0) return NULLRCB;

    int idx = -1;

    /* Step 1: same-cylinder first */
    for (int i = 0; i < *queue_cnt; i++) {
        if (request_queue[i].cylinder == current_cylinder) {
            if (idx == -1 ||
                request_queue[i].arrival_timestamp < request_queue[idx].arrival_timestamp) {
                idx = i;
            }
        }
    }

    if (idx != -1) {
        struct RCB next = request_queue[idx];
        remove_at(request_queue, queue_cnt, idx);
        return next;
    }

    /* Step 2: scan direction = 1 (towards larger cylinders) */
    if (scan_direction == 1) {
        int best_dist = 1000000000;

        // First try requests with cylinder > current
        for (int i = 0; i < *queue_cnt; i++) {
            if (request_queue[i].cylinder > current_cylinder) {
                int d = request_queue[i].cylinder - current_cylinder;
                if (d < best_dist) {
                    best_dist = d;
                    idx = i;
                }
            }
        }

        // If none are larger, choose closest in absolute sense
        if (idx == -1) {
            best_dist = 1000000000;
            for (int i = 0; i < *queue_cnt; i++) {
                int d = abs(request_queue[i].cylinder - current_cylinder);
                if (d < best_dist) {
                    best_dist = d;
                    idx = i;
                }
            }
        }
    }

    /* Step 3: scan direction = 0 (towards smaller cylinders) */
    else {
        int best_dist = 1000000000;

        // Requests with cylinder < current
        for (int i = 0; i < *queue_cnt; i++) {
            if (request_queue[i].cylinder < current_cylinder) {
                int d = current_cylinder - request_queue[i].cylinder;
                if (d < best_dist) {
                    best_dist = d;
                    idx = i;
                }
            }
        }

        // If none smaller, choose closest absolute
        if (idx == -1) {
            best_dist = 1000000000;
            for (int i = 0; i < *queue_cnt; i++) {
                int d = abs(request_queue[i].cylinder - current_cylinder);
                if (d < best_dist) {
                    best_dist = d;
                    idx = i;
                }
            }
        }
    }

    struct RCB next = request_queue[idx];
    remove_at(request_queue, queue_cnt, idx);
    return next;
}
