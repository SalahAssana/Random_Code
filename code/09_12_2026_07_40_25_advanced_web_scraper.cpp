#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <pugixml.hpp>

class WebScraper {
public:
    std::vector<std::string> scrape(const std::string& url) {
        // Create a PugiXML parser
        pugi::xml_parser parser;
        // Load the HTML from the URL
        pugi::xml_document doc;
        pugi::file_source fs(url.c_str());
        if (!parser.load(fs, doc)) {
            return {};
        }

        // Find all <div> elements with class "item"
        std::vector<pugi::xml_node> items = doc.select_nodes("//div[@class='item']").nodes();
        // Extract the text from each item
        std::vector<std::string> results;
        for (const auto& item : items) {
            std::string result;
            for (const auto& child : item.children()) {
                if (child.type() == pugi::node_text) {
                    result += child.text().get();
                }
            }
            results.push_back(result);
        }

        return results;
    }
};

int main() {
    WebScraper scraper;
    std::vector<std::string> results = scraper.scrape("https://example.com");
    for (const auto& result : results) {
        std::cout << result << "\n";
    }
    return 0;
}