package com.nova.futbolnova;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;

import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import org.junit.Test;

public final class TeamSelectionPolicyTest {
    private static final class FakeTeam {
        final String id;
        FakeTeam(String id) { this.id = id; }
    }

    @Test public void excludesTeamAlreadySelectedOnOppositeSide() {
        FakeTeam home = new FakeTeam("FN-NOVA-C35");
        FakeTeam away = new FakeTeam("FN-NOVA-RDA");
        FakeTeam third = new FakeTeam("FN-NOVA-GEN");
        List<FakeTeam> candidates = TeamSelectionPolicy.excludingId(
            Arrays.asList(home, away, third), team -> team.id, away.id
        );
        assertEquals(2, candidates.size());
        assertTrue(candidates.contains(home));
        assertTrue(candidates.contains(third));
    }

    @Test public void ignoresNullAndBlankTeamIds() {
        FakeTeam valid = new FakeTeam("FN-NOVA-C35");
        FakeTeam blank = new FakeTeam("  ");
        List<FakeTeam> candidates = TeamSelectionPolicy.excludingId(
            Arrays.asList(valid, null, blank), team -> team.id, null
        );
        assertEquals(1, candidates.size());
        assertTrue(candidates.contains(valid));
    }

    @Test public void emptyInputReturnsNoCandidates() {
        assertTrue(TeamSelectionPolicy.excludingId(
            Collections.<FakeTeam>emptyList(), team -> team.id, "FN-NOVA-C35"
        ).isEmpty());
    }

    @Test public void activeHalvesResumeOnlyWhenUserDidNotPause() {
        assertTrue(MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.FIRST_HALF, false));
        assertTrue(MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.SECOND_HALF, false));
    }

    @Test public void halftimeAndFulltimeNeverResumeAutomatically() {
        assertTrue(!MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.HALF_TIME, false));
        assertTrue(!MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.FULL_TIME, false));
    }

    @Test public void manualPauseIsPreservedAcrossLifecycleResume() {
        assertTrue(!MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.FIRST_HALF, true));
        assertTrue(!MatchLifecyclePolicy.shouldResume(MatchLifecyclePolicy.SECOND_HALF, true));
    }
}
