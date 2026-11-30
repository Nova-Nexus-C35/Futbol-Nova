package com.nova.futbolnova;

/** Allows lifecycle resume only while a half is actively being played. */
final class MatchLifecyclePolicy {
    static final int FIRST_HALF = 0;
    static final int HALF_TIME = 1;
    static final int SECOND_HALF = 2;
    static final int FULL_TIME = 3;

    private MatchLifecyclePolicy() {}

    static boolean shouldResume(int phase, boolean userPaused) {
        return !userPaused && (phase == FIRST_HALF || phase == SECOND_HALF);
    }
}
