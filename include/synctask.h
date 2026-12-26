// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef SYNCTASK_H
#define SYNCTASK_H

// EA realcore's synchronous tasks (plain C; names from SSX 3): functions the main loop runs when their time comes.
extern "C" {
// Clears the task table.
// Puts func in the task table, or updates its slot. It first runs delay ticks from now, then every interval ticks.
void SYNCTASK_add(int (*func)(void), int interval, int delay);
// Clears the slot that holds func.
void SYNCTASK_del(int (*func)(void));
// Runs every task that is due, passing arg and the ticks since it was due. Returns the OR of their results.
int SYNCTASK_run(int arg);
// Runs the tasks for up to ticks ticks, stopping early when one returns nonzero.
int SYNCTASK_runticks(int ticks);
}

#endif /* SYNCTASK_H */
