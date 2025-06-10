#include <iostream>
#include <fstream>
#include <cassert>

#include "json_reader.h"

using namespace std;

using namespace catalogue;
using namespace renderer;

int main() {
    TransportCatalogue catalogue;
    JsonReader reader;

    std::ifstream j1("s10_final_opentest_1.json");
    std::ofstream j2("out.json");
    //std::ifstream test("s10_final_opentest_3_answer.json");

    reader.ParseStream(j1);
    reader.FillCatalogue(catalogue);
    const Params &render_settings = reader.FillRenderSettings();

    MapRenderer map_renderer(render_settings);
    RequestHandler handler(catalogue, map_renderer);
    reader.ParseRequests(handler, j2);

    j2.close();
    // std::ifstream out("out.json");
    // std::string line1, line2;
    // while (std::getline(out, line1) && std::getline(test, line2)) {
    //     assert(line1 == line2);
    // }

    // return 0;
}