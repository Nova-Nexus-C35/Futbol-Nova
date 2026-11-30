package com.nova.futbolnova;

import android.content.Context;
import android.content.SharedPreferences;
import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

/** Small offline-only history of completed friendly matches. */
final class MatchHistoryStore {
    private static final String PREFS = "futbol_nova_match_history";
    private static final String KEY_RESULTS = "results";
    private static final int MAX_RESULTS = 50;
    private final SharedPreferences preferences;

    MatchHistoryStore(Context context) {
        preferences = context.getSharedPreferences(PREFS, Context.MODE_PRIVATE);
    }

    boolean recordFinalResult(String homeId, String homeName, String awayId, String awayName,
                              String stadiumId, String stadiumName, int homeScore, int awayScore,
                              int minutesPerHalf, JSONObject statistics, long playedAtMillis) {
        try {
            JSONObject entry = new JSONObject();
            entry.put("home_team_id", homeId);
            entry.put("home_team_name", homeName);
            entry.put("away_team_id", awayId);
            entry.put("away_team_name", awayName);
            entry.put("stadium_id", stadiumId);
            entry.put("stadium_name", stadiumName);
            entry.put("home_score", homeScore);
            entry.put("away_score", awayScore);
            entry.put("minutes_per_half", minutesPerHalf);
            entry.put("statistics", statistics == null ? new JSONObject() : statistics);
            entry.put("played_at", playedAtMillis);

            JSONArray old = new JSONArray(preferences.getString(KEY_RESULTS, "[]"));
            JSONArray updated = new JSONArray();
            updated.put(entry);
            for (int i = 0; i < old.length() && i < MAX_RESULTS - 1; i++) {
                JSONObject previous = old.optJSONObject(i);
                if (previous != null) updated.put(previous);
            }
            return preferences.edit().putString(KEY_RESULTS, updated.toString()).commit();
        } catch (JSONException | RuntimeException error) {
            return false;
        }
    }

    JSONArray getRecent(int limit) {
        JSONArray result = new JSONArray();
        if (limit <= 0) return result;
        try {
            JSONArray stored = new JSONArray(preferences.getString(KEY_RESULTS, "[]"));
            for (int i = 0; i < stored.length() && i < Math.min(limit, MAX_RESULTS); i++) {
                JSONObject item = stored.optJSONObject(i);
                if (item != null) result.put(item);
            }
        } catch (JSONException | RuntimeException ignored) {
            // A damaged history entry must not prevent the game from starting.
        }
        return result;
    }
}
