#include "artistList.hpp"
#include <iostream>

Artist::Artist(const std::string & artist_id, const std::string & artist_name, int total_followers, std::string genres[Artist::max_genres], int popularity) {
    this->artist_id = artist_id;
    this->artist_name = artist_name;
    this->total_followers = total_followers;
    this->popularity = popularity;

    for (std::size_t i = 0; i < Artist::max_genres; i++) {
        this->genres[i] = genres[i];
    }
}

void Artist::printArtist() const{
    std::cout << "Artist ID: " << artist_id << "\n";
    std::cout << "Artist Name: " << artist_name << "\n";
    std::cout << "Total Followers: " << total_followers << "\n";
    std::cout << "Genres: ";
    for (std::size_t i = 0; i < Artist::max_genres; i++) {
        if (!genres[i].empty()) {
            std::cout << genres[i] << ", ";
        }
    }
    std::cout << "Popularity: " << popularity << "\n";
}

const std::string& Artist::name() const {
    return artist_name;
}

const std::string& Artist::id() const {
    return artist_id;
}