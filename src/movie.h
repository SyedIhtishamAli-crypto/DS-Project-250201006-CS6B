#ifndef MOVIE_H
#define MOVIE_H

#include <string>

struct Movie {
    int Movie_ID;
    std::string Title;
    std::string Genre;
    int Release_Year;

    Movie() : Movie_ID(0), Title(""), Genre(""), Release_Year(0) {}
    Movie(int id, std::string title, std::string genre, int year)
        : Movie_ID(id), Title(title), Genre(genre), Release_Year(year) {}
};

const int NUM_GENRES = 6;
const std::string GENRES[NUM_GENRES] = {"Action", "Sci-Fi", "Drama", "Comedy", "Horror", "Thriller"};

#endif
