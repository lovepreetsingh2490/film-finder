#pragma once

#include "Movie.h"
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void draw() override;
    void exit() override;
    void keyPressed(int key) override;
    void mousePressed(int x, int y, int button) override;
    void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
    void urlResponse(ofHttpResponse& response);

private:
    // Loading films
    void search();
    void showCategory(int index);
    void loadPage(int page);

    // Drawing
    void drawToolbar();
    void drawList();
    void drawDetails();
    void drawButton(const ofRectangle& area, const std::string& label, bool active);
    void drawWrapped(const ofTrueTypeFont& font, const std::string& text,
                     float x, float& y, float width);
    const ofImage* getPoster(const std::string& path);

    // Layout, recalculated from the window size
    ofRectangle searchBox() const;
    ofRectangle searchButton() const;
    ofRectangle categoryButton(int index) const;
    ofRectangle previousButton() const;
    ofRectangle nextButton() const;
    ofRectangle listPanel() const;
    ofRectangle detailPanel() const;

    ofTrueTypeFont titleFont;
    ofTrueTypeFont bodyFont;

    std::vector<Movie> movies;
    std::map<std::string, ofImage> posters;  // keyed by TMDB poster path
    std::string apiKey;
    std::string query;       // text in the search box
    std::string lastSearch;  // empty while browsing a category
    std::string status;      // loading, empty and error messages

    int category = 0;
    int page = 1;
    int totalPages = 1;
    int selected = -1;
    int requestNumber = 0;  // lets replies to older requests be ignored
    bool searchFocused = false;
    float listScroll = 0.0f;
    float listHeight = 0.0f;
    float detailScroll = 0.0f;
    float detailHeight = 0.0f;
};
