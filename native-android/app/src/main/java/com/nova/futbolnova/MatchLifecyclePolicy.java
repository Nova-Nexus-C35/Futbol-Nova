package com.nova.futbolnova;

/** Decides whether returning to the foreground may resume the simulation. */
final class MatchLifecyclePolicy {
    static final int FIRST_HALF = 0;
    static final int HALF_TIME = 1;
    static final int SECOND_HALF = 2;
    static final int FULL_TIME = 3;

    private MatchLifecyclePolicy() {}

    static boolean shouldResume(int matchPhase, boolean userPaused) {
        return !userPaused && (matchPhase == FIRST_HALF || matchPhase == SECOND_HALF);
    }
}
