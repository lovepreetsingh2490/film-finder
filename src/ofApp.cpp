#include "ofApp.h"

#include "TextUtils.h"

namespace {
const std::string apiBase = "https://api.themoviedb.org/3";
const std::string imageBase = "https://image.tmdb.org/t/p/w342";
const std::array<std::string, 4> categoryPaths = {"popular", "top_rated", "now_playing", "upcoming"};
const std::array<std::string, 4> categoryNames = {"Popular", "Top rated", "Now playing", "Upcoming"};

const ofColor background(18, 20, 28);
const ofColor panel(30, 33, 45);
const ofColor highlight(70, 80, 120);
const ofColor accent(245, 197, 66);
const ofColor textColour(235, 235, 240);

const float margin = 16.0f;
const float cardHeight = 110.0f;
const size_t maxQueryLength = 60;

// Restricts drawing to one panel. OpenGL measures y from the bottom.
void startClip(const ofRectangle& area) {
    glEnable(GL_SCISSOR_TEST);
    glScissor(area.x, ofGetHeight() - area.getBottom(), area.width, area.height);
}

void endClip() {
    glDisable(GL_SCISSOR_TEST);
}
}  // namespace

void ofApp::setup() {
    ofSetWindowTitle("Film Finder");
    ofBackground(background);

    ofTrueTypeFontSettings settings(OF_TTF_SANS, 18);
    settings.addRanges(ofAlphabet::Latin);
    titleFont.load(settings);
    settings.fontSize = 11;
    bodyFont.load(settings);

    // The key is read from a file that is not committed to the repository.
    apiKey = ofTrim(ofBufferFromFile("apikey.txt").getText());
    ofRegisterURLNotification(this);

    if (apiKey.empty()) {
        status = "No API key. Put your TMDB v3 key in bin/data/apikey.txt and restart.";
    } else {
        showCategory(0);
    }
}

void ofApp::exit() {
    ofUnregisterURLNotification(this);
}

void ofApp::search() {
    const std::string trimmed = ofTrim(query);
    if (trimmed.empty()) {
        showCategory(category);
        return;
    }
    lastSearch = trimmed;
    loadPage(1);
}

void ofApp::showCategory(int index) {
    category = index;
    query.clear();
    lastSearch.clear();
    loadPage(1);
}

void ofApp::loadPage(int newPage) {
    if (apiKey.empty()) return;

    page = newPage;
    movies.clear();
    selected = -1;
    listScroll = 0.0f;
    detailScroll = 0.0f;
    status = "Loading...";

    std::string url = apiBase;
    if (lastSearch.empty()) {
        url += "/movie/" + categoryPaths[category] + "?";
    } else {
        url += "/search/movie?query=" + urlEncode(lastSearch) + "&";
    }
    url += "api_key=" + urlEncode(apiKey) + "&page=" + ofToString(page);
    ofLoadURLAsync(url, "list:" + ofToString(++requestNumber));
}

void ofApp::urlResponse(ofHttpResponse& response) {
    const std::string name = response.request.name;

    if (name.rfind("poster:", 0) == 0) {
        // A failed poster stays unallocated and is drawn as "N/A".
        if (response.status == 200) posters[name.substr(7)].load(response.data);
        return;
    }
    if (name != "list:" + ofToString(requestNumber)) return;

    if (response.status == 401) {
        status = "TMDB rejected the API key. Check bin/data/apikey.txt.";
        return;
    }
    if (response.status != 200) {
        status = "Could not reach TMDB (code " + ofToString(response.status) +
                 "). Check your connection and try again.";
        return;
    }

    const ofJson json = ofJson::parse(response.data.getText(), nullptr, false);
    if (json.is_discarded() || !json.contains("results") || !json["results"].is_array()) {
        status = "TMDB sent data that could not be read.";
        return;
    }
    for (const auto& item : json["results"]) movies.push_back(Movie::fromJson(item));

    // TMDB does not serve pages above 500.
    totalPages = ofClamp(json.value("total_pages", 1), 1, 500);
    status = movies.empty() ? "No films found." : "";
    if (!movies.empty()) selected = 0;
}

// Downloads each poster once, then returns it from the cache.
const ofImage* ofApp::getPoster(const std::string& path) {
    if (path.empty()) return nullptr;
    auto found = posters.find(path);
    if (found == posters.end()) {
        posters[path];  // placeholder, so it is not requested twice
        ofLoadURLAsync(imageBase + path, "poster:" + path);
        return nullptr;
    }
    return found->second.isAllocated() ? &found->second : nullptr;
}

ofRectangle ofApp::searchBox() const {
    return {margin, margin, ofGetWidth() - 3 * margin - 100, 34};
}

ofRectangle ofApp::searchButton() const {
    return {ofGetWidth() - margin - 100, margin, 100, 34};
}

ofRectangle ofApp::categoryButton(int index) const {
    return {margin + index * 118.0f, 62, 110, 30};
}

ofRectangle ofApp::previousButton() const {
    return {margin, ofGetHeight() - 46.0f, 80, 30};
}

ofRectangle ofApp::nextButton() const {
    return {listPanel().getRight() - 80, ofGetHeight() - 46.0f, 80, 30};
}

ofRectangle ofApp::listPanel() const {
    return {margin, 108, std::max(260.0f, ofGetWidth() * 0.38f), ofGetHeight() - 162.0f};
}

ofRectangle ofApp::detailPanel() const {
    const float left = listPanel().getRight() + margin;
    return {left, 108, ofGetWidth() - left - margin, ofGetHeight() - 124.0f};
}

void ofApp::draw() {
    drawToolbar();
    drawList();
    drawDetails();
}

void ofApp::drawButton(const ofRectangle& area, const std::string& label, bool active) {
    ofSetColor(active ? accent : highlight);
    ofDrawRectRounded(area, 6);
    ofSetColor(active ? background : textColour);
    bodyFont.drawString(label, area.x + (area.width - bodyFont.stringWidth(label)) / 2,
                        area.y + area.height / 2 + 5);
}

// Draws wrapped text with its top at y, then moves y below it.
void ofApp::drawWrapped(const ofTrueTypeFont& font, const std::string& text,
                        float x, float& y, float width) {
    const std::string wrapped = wrapText(
        text, width, [&](const std::string& s) { return font.stringWidth(s); });
    font.drawString(wrapped, x, y + font.getSize());
    const auto lines = std::count(wrapped.begin(), wrapped.end(), '\n') + 1;
    y += lines * font.getLineHeight() + 6;
}

void ofApp::drawToolbar() {
    const ofRectangle box = searchBox();
    ofSetColor(searchFocused ? highlight : panel);
    ofDrawRectRounded(box, 6);
    ofSetColor(textColour);
    const bool showHint = query.empty() && !searchFocused;
    const bool showCaret = searchFocused && std::fmod(ofGetElapsedTimef(), 1.0f) < 0.5f;
    bodyFont.drawString(showHint ? "Search for a film..." : query + (showCaret ? "|" : ""),
                        box.x + 10, box.y + 22);

    drawButton(searchButton(), "Search", false);
    for (int i = 0; i < 4; ++i) {
        drawButton(categoryButton(i), categoryNames[i], lastSearch.empty() && category == i);
    }
}

void ofApp::drawList() {
    const ofRectangle area = listPanel();
    ofSetColor(panel);
    ofDrawRectRounded(area, 6);

    startClip(area);
    float y = area.y - listScroll;
    if (!status.empty()) {
        ofSetColor(textColour);
        float messageY = area.y + 12;
        drawWrapped(bodyFont, status, area.x + 12, messageY, area.width - 24);
    }
    for (size_t i = 0; i < movies.size(); ++i, y += cardHeight) {
        if (y + cardHeight < area.y || y > area.getBottom()) continue;  // off screen

        const Movie& movie = movies[i];
        if (static_cast<int>(i) == selected) {
            ofSetColor(highlight);
            ofDrawRectangle(area.x, y, area.width, cardHeight - 2);
        }
        const ofImage* poster = getPoster(movie.posterPath);
        ofSetColor(255);
        if (poster) {
            poster->draw(area.x + 8, y + 7, 64, 96);
        } else {
            ofSetColor(background);
            ofDrawRectangle(area.x + 8, y + 7, 64, 96);
            ofSetColor(textColour);
            bodyFont.drawString("N/A", area.x + 27, y + 60);
        }
        ofSetColor(textColour);
        float textY = y + 14;
        drawWrapped(bodyFont, movie.title, area.x + 84, textY, area.width - 96);
        ofSetColor(accent);
        drawWrapped(bodyFont, movie.releaseDate, area.x + 84, textY, area.width - 96);
    }
    endClip();
    listHeight = movies.size() * cardHeight;

    if (!movies.empty()) {
        if (page > 1) drawButton(previousButton(), "Previous", false);
        if (page < totalPages) drawButton(nextButton(), "Next", false);
        ofSetColor(textColour);
        const std::string label = "Page " + ofToString(page) + " of " + ofToString(totalPages);
        bodyFont.drawString(label, area.getCenter().x - bodyFont.stringWidth(label) / 2,
                            ofGetHeight() - 26);
    }
}

void ofApp::drawDetails() {
    const ofRectangle area = detailPanel();
    ofSetColor(panel);
    ofDrawRectRounded(area, 6);
    if (selected < 0) return;

    const Movie& movie = movies[selected];
    const float x = area.x + 20;
    const float width = area.width - 40;
    float y = area.y + 20 - detailScroll;
    const float startY = y;

    startClip(area);
    const ofImage* poster = getPoster(movie.posterPath);
    if (poster) {
        ofSetColor(255);
        poster->draw(x, y, 200, 300);
    } else {
        ofSetColor(background);
        ofDrawRectangle(x, y, 200, 300);
        ofSetColor(textColour);
        bodyFont.drawString("N/A", x + 87, y + 155);
    }
    y += 318;

    ofSetColor(accent);
    drawWrapped(titleFont, movie.title, x, y, width);
    ofSetColor(textColour);
    drawWrapped(bodyFont, "Released: " + movie.releaseDate, x, y, width);
    drawWrapped(bodyFont, "Rating: " + formatRating(movie.rating, movie.votes), x, y, width);
    y += 10;
    drawWrapped(bodyFont, movie.overview, x, y, width);
    endClip();
    detailHeight = y - startY + 40;
}

void ofApp::keyPressed(int key) {
    if (!searchFocused) return;
    if (key == OF_KEY_RETURN) {
        search();
    } else if (key == OF_KEY_BACKSPACE) {
        if (!query.empty()) query.pop_back();
    } else if (key >= 32 && key < 127 && query.size() < maxQueryLength) {
        query += static_cast<char>(key);
    }
}

void ofApp::mousePressed(int x, int y, int /*button*/) {
    searchFocused = searchBox().inside(x, y);

    if (searchButton().inside(x, y)) search();
    for (int i = 0; i < 4; ++i) {
        if (categoryButton(i).inside(x, y)) showCategory(i);
    }
    if (!movies.empty() && page > 1 && previousButton().inside(x, y)) {
        loadPage(page - 1);
    } else if (!movies.empty() && page < totalPages && nextButton().inside(x, y)) {
        loadPage(page + 1);
    }

    const ofRectangle area = listPanel();
    if (area.inside(x, y)) {
        const int index = static_cast<int>((y - area.y + listScroll) / cardHeight);
        if (index >= 0 && index < static_cast<int>(movies.size())) {
            selected = index;
            detailScroll = 0.0f;
        }
    }
}

// Scrolls only the panel under the mouse, without going past either end.
void ofApp::mouseScrolled(int x, int y, float /*scrollX*/, float scrollY) {
    const float step = scrollY * 40.0f;
    if (listPanel().inside(x, y)) {
        listScroll = ofClamp(listScroll - step, 0, std::max(0.0f, listHeight - listPanel().height));
    } else if (detailPanel().inside(x, y)) {
        detailScroll = ofClamp(detailScroll - step, 0,
                               std::max(0.0f, detailHeight - detailPanel().height));
    }
}
