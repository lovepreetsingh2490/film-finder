# Film Finder

openFrameworks app that searches films with The Movie Database (TMDB) API.

## Features
- Search by title, or browse Popular, Top rated, Now playing and Upcoming.
- Results list with posters and paging; detail panel with release date, rating and plot.
- Messages for a missing or rejected key, no results and network errors.

## Run it
1. Install openFrameworks 0.12 (https://openframeworks.cc/download/).
2. Create a project with the Project Generator and copy this `src` folder into it.
3. Put a free TMDB v3 API key (https://www.themoviedb.org/settings/api) in `bin/data/apikey.txt`.
4. Build and run (`make && make run` in the MSYS2 UCRT64 shell; use the ucrt64 release of openFrameworks).

No addons are needed.

This product uses the TMDB API but is not endorsed or certified by TMDB.


