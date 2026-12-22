#ifndef DATA_GENERATOR_H
#define DATA_GENERATOR_H

#include "movie.h"
#include <random>



inline Movie* generateMovies(int count, unsigned int seed = 42) {
    Movie* movies = new Movie[count];
    int* ids = new int[count];

    for (int i = 0; i < count; i++) {
        ids[i] = 100000 + i;
    }

    
    std::mt19937 rng(seed);
    for (int i = count - 1; i > 0; i--) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    std::uniform_int_distribution<int> yearDist(1980, 2026);
    for (int i = 0; i < count; i++) {
        int id = ids[i];
        std::string title = "CineScope_Title_" + std::to_string(id);
        std::string genre = GENRES[i % NUM_GENRES]; // Uniform distribution across 6 genres
        int year = yearDist(rng);
        movies[i] = Movie(id, title, genre, year);
    }

    delete[] ids;
    return movies;
}

#endif
