// must complete parse_csv function for code to work properly with .csv files
#include <artistList.hpp>
#include <istream>
#include <iostream>

// helper function provided to parse genres WITH square brackets
static void parse_genres(std::istream & file, std::string genres[Artist::max_genres]) {
    std::string temp;

    std::getline(file, temp, '[');
    std::getline(file, temp, ']');

    auto genre_idx = 0u;
    for(auto start = 0u; start < temp.size() and genre_idx < Artist::max_genres; ){
        auto start_quote = temp.find_first_of('\'', start) + 1;
        auto end_quote = temp.find_first_of('\'', start_quote);
        
        genres[genre_idx] = temp.substr(start_quote, end_quote - start_quote);
        ++genre_idx;

        start = end_quote + 1;
    }
    
    while(genre_idx < Artist::max_genres){
        genres[genre_idx] = "";
        ++genre_idx;
    }
}

// parse_csv needs to be written by the students
ArtistList parse_csv(std::istream& file) {
    ArtistList list;

    std::string header;
    std::getline(file, header);

    while (true) {
        std::string artist_id;
        if (!std::getline(file, artist_id, ',')) {
            break;
        }

        std::string artist_name;
        if (!std::getline(file, artist_name, ',')) {
            break;
        }

        std::string followers_str;
        if (!std::getline(file, followers_str, ',')) {
            break;
        }

        int total_followers = 0;
        if (!followers_str.empty()) {
            try {
                total_followers = std::stoi(followers_str);
            } catch (...) {
                total_followers = 0;
            }
        }

        std::string genres[Artist::max_genres];
        parse_genres(file, genres);

        std::string popularity_str;
        if (!std::getline(file, popularity_str)) {
            break;
        }

        if (!popularity_str.empty() && popularity_str[0] == ',') {
            popularity_str.erase(0, 1);
        }

        int popularity = 0;
        if (!popularity_str.empty()) {
            try {
                popularity = std::stoi(popularity_str);
            } catch (...) {
                popularity = 0;
            }
        }

        Artist artist(artist_id, artist_name, total_followers, genres, popularity);
        list.appendArtist(artist);
    }

    return list;
}