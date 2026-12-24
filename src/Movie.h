#pragma once

#include "ofMain.h"

// One film, as returned by the TMDB list and search endpoints.
struct Movie {
    std::string title;
    std::string releaseDate;
    std::string overview;
    std::string posterPath;
    float rating = 0.0f;
    int votes = 0;

    // TMDB can send null or omit fields, so each one is type-checked.
    static Movie fromJson(const ofJson& json) {
        auto text = [&](const char* key, const std::string& fallback) {
            if (json.contains(key) && json[key].is_string()) {
                const std::string value = json[key].get<std::string>();
                if (!value.empty()) return value;
            }
            return fallback;
        };

        Movie movie;
        movie.title = text("title", "Untitled");
        movie.releaseDate = text("release_date", "Unknown release date");
        movie.overview = text("overview", "No plot summary available.");
        movie.posterPath = text("poster_path", "");
        if (json.contains("vote_average") && json["vote_average"].is_number()) {
            movie.rating = json["vote_average"].get<float>();
        }
        if (json.contains("vote_count") && json["vote_count"].is_number()) {
            movie.votes = json["vote_count"].get<int>();
        }
        return movie;
    }
};
