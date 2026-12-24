# Film Finder

openFrameworks app that searches films with The Movie Database (TMDB) API.

## Features
- Search by title, or browse Popular, Top rated, Now playing and Upcoming.
- Results list with posters and paging; detail panel with release date, rating and plot.
- Messages for a missing or rejected key, no results and network errors.

## Run it
1. Install Visual Studio 2026 with the "Desktop development with C++" workload.
2. Download the openFrameworks release for Visual Studio 2026 (https://openframeworks.cc/download/) and unzip it.
3. Open its Project Generator, import this folder and click Update. This points the project at your copy of openFrameworks.
4. Put a free TMDB v3 API key (https://www.themoviedb.org/settings/api) in `bin/data/apikey.txt`.
5. Open `FilmFinder.sln`, select Release and x64, and press Ctrl+F5.

No addons are needed.

This product uses the TMDB API but is not endorsed or certified by TMDB.


