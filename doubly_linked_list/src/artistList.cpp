#include "artistList.hpp"
#include <iostream>

ArtistList::ArtistEntry::ArtistEntry(ArtistList* list, const Artist& a) {
    this->list = list;
    this->artist = a;
    this->next = nullptr;
    this->prev = nullptr;
}

// Allocate a new artist list
ArtistList::ArtistList() {
    length = 0;
    first = nullptr;
    last = nullptr;
}

std::size_t ArtistList::size() const {
    return length;
}

bool ArtistList::is_empty() const {
    return length == 0;
}

ArtistList::ArtistList(const ArtistList & list) {
    length = 0;
    first = nullptr;
    last = nullptr;

    ArtistEntry* curr = list.first;
    while (curr != nullptr) {
        appendArtist(curr->artist);
        curr = curr->next;
    }
}

// Delete a artist list (and all entries)
ArtistList::~ArtistList() noexcept {
    ArtistEntry* curr = first;
    while (curr != nullptr) {
        ArtistEntry* next_node = curr->next;
        delete curr;
        curr = next_node;
    }

    first = nullptr;
    last = nullptr;
    length = 0;
}

// prepend an artist at the beginning of list
void ArtistList::prependArtist(const Artist& a) {
    ArtistEntry* node = new ArtistEntry(this, a);

    if (is_empty()) {
        first = node;
        last = node;
    } else {
        node->next = first;
        first->prev = node;
        first = node;
    }
    
    ++length;
}

// append an artist to the end of the list
void ArtistList::appendArtist(const Artist& a) {
    ArtistEntry* node = new ArtistEntry(this, a);

    if (is_empty()) {
        // first node in list
        first = node;
        last = node;
    } else {
        // link new node after current last
        node->prev = last;
        last->next = node;
        last = node;
    }

    ++length;
}

// remove the first artist from the list
void ArtistList::removeFirstArtist() {
    if (is_empty()) {
        return;
    }

    ArtistEntry* old_first = first;

    if (first == last) {
        first = nullptr;
        last = nullptr;
    } else {
        first = first->next;
        first->prev = nullptr;
    }

    delete old_first;
    --length;
}

// remove last artist from the list
void ArtistList::removeLastArtist() {
    if (is_empty()) {
        return;
    }

    ArtistEntry* old_last = last;

    if (first == last) {
        // only one node
        first = nullptr;
        last = nullptr;
    } else {
        // move last backward
        last = last->prev;
        last->next = nullptr;
    }

    delete old_last;
    --length;
}

// print an artist list
void ArtistList::printArtistList() const {
    ArtistEntry* curr = first;
    while (curr != nullptr) {
        curr->artist.printArtist();
        curr = curr->next;
    }
}

// find an artist by name in an unsorted list
Artist *ArtistList::findArtistName(const std::string& name) const {
    ArtistEntry* curr = first;
    while (curr != nullptr) {
        if (curr->artist.name() == name) {
            return &curr->artist;
        }
        curr = curr->next;
    }
    return nullptr;
}

// remove artist by name in an unsorted list
void ArtistList::removeArtistbyName(const std::string & name) {
    ArtistEntry* curr = first;

    while (curr != nullptr) {
        if (curr->artist.name() == name) {

            if (curr == first) {
                removeFirstArtist();
                return;
            }

            if (curr == last) {
                removeLastArtist();
                return;
            }

            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;

            delete curr;
            --length;
            return;
        }

        curr = curr->next;
    }
}

void ArtistList::insertArtistAt(std::size_t index, const Artist& artist) {
    if (index > length) {
        return;
    }

    if (index == 0) {
        prependArtist(artist);
        return;
    }

    if (index == length) {
        appendArtist(artist);
        return;
    }

    ArtistEntry* curr = first;
    for (std::size_t i = 0; i < index; i++) {
        curr = curr->next;
    }

    ArtistEntry* node = new ArtistEntry(this, artist);

    node->next = curr;
    node->prev = curr->prev;

    curr->prev->next = node;
    curr->prev = node;

    ++length;
}

Artist * ArtistList::at(size_t index) {
    if (index >= length) {
        return nullptr;
    }

    ArtistEntry* curr = first;
    for (std::size_t i = 0; i < index; i++) {
        curr = curr->next;
    }

    return &curr->artist;
}

const Artist * ArtistList::at(size_t index) const {
    if (index >= length) {
        return nullptr;
    }

    ArtistEntry* curr = first;
    for (std::size_t i = 0; i < index; i++) {
        curr = curr->next;
    }

    return &curr->artist;
}

Artist* ArtistList::firstArtist() {
    if (first == nullptr) {
        return nullptr;
    }
    return &first->artist;
}

const Artist* ArtistList::  firstArtist() const {
    if (first == nullptr) {
        return nullptr;
    }
    return &first->artist;
}

Artist* ArtistList:: lastArtist() {
    if (last == nullptr) {
        return nullptr;
    }
    return &last->artist;
}

const Artist* ArtistList:: lastArtist() const {
    if (last == nullptr) {
        return nullptr;
    }
    return &last->artist;
}
