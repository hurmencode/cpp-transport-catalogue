#include "json_reader.h"

#include <algorithm>
#include <sstream>

using namespace std::string_literals;

namespace {

void BuildRouteItem(json::Array &result, const router::RouteInfo::Moving &item) {
  result.emplace_back(json::Builder{}.
    StartDict().
      Key("type").Value("Bus").
      Key("bus").Value(std::string(item.routename)).
      Key("time").Value(item.time.count()).
      Key("span_count").Value(static_cast<int>(item.steps_count)).
    EndDict().
  Build());
}

void BuildRouteItem(json::Array &result, const router::RouteInfo::Waiting &item) {
  result.emplace_back(json::Builder{}.
    StartDict().
      Key("type").Value("Wait").
      Key("stop_name").Value(std::string(item.stopname)).
      Key("time").Value(item.time.count()).
    EndDict().
  Build());
}

}

std::vector<std::string_view> JsonReader::ParseRoute(const json::Dict &requests) {

    std::vector<std::string_view> stops;
    for (const auto &stop : requests.at("stops").AsArray()) {
        stops.push_back(stop.AsString());
    }

    if (!requests.at("is_roundtrip").AsBool()) {
        auto copy = stops;
        stops.insert(stops.end(), ++copy.rbegin(), copy.rend());
    }

    return stops;
}

std::pair<const geo::Coordinates, std::map<std::string_view, int>> JsonReader::ParseStop(const json::Dict &requests) {
    std::map<std::string_view, int> distances;

    auto lat = requests.at("latitude"s).AsDouble();
    auto lng = requests.at("longitude"s).AsDouble();
    for (const auto& stop :requests.at("road_distances"s).AsDict()){
        distances.insert({stop.first, stop.second.AsInt()});
    }

    return {{lat, lng}, distances};
}

void JsonReader::ParseBaseRequests(const json::Array &requests) {
    for (const auto &request : requests) {
        BaseRequestDescription request_description;
        const auto &request_map = request.AsDict();
        request_description.name = request_map.at("name").AsString();

        if (request_map.at("type").AsString() == "Bus") {
            request_description.type = TypeRequest::qRoute;
            request_description.stops = ParseRoute(request_map);
            request_description.is_roundtrip = request_map.at("is_roundtrip").AsBool();
        } 
        
        if (request_map.at("type").AsString() == "Stop") {
            request_description.type = TypeRequest::qStop;
            request_description.coordinates = ParseStop(request_map).first;
            request_description.distances = ParseStop(request_map).second;
        }

        base_requests_.push_back(std::move(request_description));
    }
}

svg::Color SerializeColor(const json::Node &request) {
    if (request.IsString()) {
        return request.AsString();
    }

    if (request.IsArray()) {
        const auto &color_array = request.AsArray();

        if (color_array.size() == 3) {
            return svg::Rgb{static_cast<unsigned char>(color_array.at(0).AsInt()),
                            static_cast<unsigned char>(color_array.at(1).AsInt()),
                            static_cast<unsigned char>(color_array.at(2).AsInt())};
        }

        if (color_array.size() == 4) {
            return svg::Rgba{static_cast<unsigned char>(color_array.at(0).AsInt()),
                            static_cast<unsigned char>(color_array.at(1).AsInt()),
                            static_cast<unsigned char>(color_array.at(2).AsInt()),
                            color_array.at(3).AsDouble()};
        }
    }

    return svg::NoneColor;
}

void JsonReader::ParseRenderSettings(const json::Dict &request) {
    render_settings_.width_ = request.at("width").AsDouble();
    render_settings_.height_ = request.at("height").AsDouble();

    render_settings_.padding_ = request.at("padding").AsDouble();

    render_settings_.line_width_ = request.at("line_width").AsDouble();
    render_settings_.stop_radius_ = request.at("stop_radius").AsDouble();

    render_settings_.route_label_font_size_ = static_cast<unsigned>(request.at("bus_label_font_size").AsInt());
    render_settings_.route_label_offset_ = {
        request.at("bus_label_offset").AsArray().at(0).AsDouble(),
        request.at("bus_label_offset").AsArray().at(1).AsDouble()
    };

    render_settings_.stop_label_font_size_ = static_cast<unsigned>(request.at("stop_label_font_size").AsInt());
    render_settings_.stop_label_offset_ = {
        request.at("stop_label_offset").AsArray().at(0).AsDouble(),
        request.at("stop_label_offset").AsArray().at(1).AsDouble()
    };

    render_settings_.underlayer_color_ = SerializeColor(request.at("underlayer_color"));
    render_settings_.underlayer_width_ = request.at("underlayer_width").AsDouble();

     for (const auto &color : request.at("color_palette").AsArray()) {
        render_settings_.color_palette_.push_back(SerializeColor(color));
    }
}

void JsonReader::ParseStatRequests(const json::Array &requests) {
    for (const auto &request : requests) {
        StatRequestDescription new_request;
        const auto &request_map = request.AsDict();
        new_request.id = request_map.at("id").AsInt();

        const auto &type_request = request_map.at("type").AsString();

        if (type_request == "Bus") {
            new_request.type = TypeRequest::qRoute;
            new_request.name = request_map.at("name").AsString();
        } else if (type_request == "Stop") {
            new_request.type = TypeRequest::qStop;
            new_request.name = request_map.at("name").AsString();
        } else if (type_request == "Map") {
            new_request.type = TypeRequest::qMap;
        } else if (type_request == "Route") {
            new_request.type = TypeRequest::qPath;
            new_request.path_from = request_map.at("from").AsString();
            new_request.path_to = request_map.at("to").AsString();
        }

        stat_requests_.push_back(std::move(new_request));
    }
}

void JsonReader::ParseRouterSettings(const json::Dict &requests) {
    router_settings_.bus_wait_time = std::chrono::minutes(requests.at("bus_wait_time").AsInt());
    router_settings_.bus_velocity = requests.at("bus_velocity").AsDouble();
}

void JsonReader::ParseStream(std::istream &ist) {
    node_ = json::Load(ist).GetRoot();

    for (const auto &[key, value] : node_.AsDict()) {
        if (key == "base_requests") {
            ParseBaseRequests(value.AsArray());
        } else if (key == "stat_requests") {
            ParseStatRequests(value.AsArray());
        } else if (key == "render_settings") {
            ParseRenderSettings(value.AsDict());
        } else if (key == "routing_settings") {
            ParseRouterSettings(value.AsDict());
        }
    }
}

void JsonReader::FillCatalogue(catalogue::TransportCatalogue &catalogue) const {
    std::vector sorted_commands(base_requests_.begin(), base_requests_.end());
    std::sort(sorted_commands.begin(), sorted_commands.end(), [](const BaseRequestDescription &lhs, const BaseRequestDescription &rhs) {
                return lhs.type > rhs.type;
            });

    for (const auto& command : sorted_commands){
        if (command.type == TypeRequest::qStop) {
            catalogue.AddStop(command.name, command.coordinates);
        }
    }

    for (const auto& command : sorted_commands){
        if (command.type == TypeRequest::qStop) {
            for (const auto distance : command.distances) {
                catalogue.SetStopsDistance(catalogue.FindStop(command.name), catalogue.FindStop(distance.first), distance.second);
            }
        }
    }

    for (const auto &command : sorted_commands) {
        if (command.type == TypeRequest::qRoute) {
            catalogue.AddBus(command.name, command.stops, command.is_roundtrip);
        }
    }

}

const renderer::Params &JsonReader::FillRenderSettings() const {
    return render_settings_;
}

const router::Params &JsonReader::FillRouterSettings() const {
    return router_settings_;
}

void JsonReader::ParseRequests(const RequestHandler &handler, std::ostream &out) const {
    std::stringstream ss;
    json::Array result;
    for (const auto &[id, type, name, from, to] : stat_requests_) {
        const auto route_info = handler.GetRouteInfo(name);
        switch (type) {
        case TypeRequest::qRoute:
             if(route_info != nullptr) {
                result.emplace_back(json::Builder{}.
                    StartDict().
                    Key("request_id").Value(id).
                    Key("curvature").Value(static_cast<double>(route_info->curv)).
                    Key("route_length").Value(static_cast<int>(route_info->route_lengh)).
                    Key("stop_count").Value(static_cast<int>(route_info->stops_on_route)).
                    Key("unique_stop_count").Value(static_cast<int>(route_info->unique_stops)).
                    EndDict().
                Build()).AsDict();
            } else {
                result.emplace_back(json::Builder{}.
                    StartDict().
                    Key("request_id").Value(id).
                    Key("error_message").Value("not found"s).
                    EndDict().
                Build()).AsDict();
            }

            break;

        case TypeRequest::qStop:
            if(handler.GetStop(name) == nullptr){
                result.emplace_back(json::Builder{}.
                    StartDict().
                    Key("request_id").Value(id).
                    Key("error_message").Value("not found"s).
                    EndDict().
                    Build()).AsDict();
            } else {
                try {
                    json::Array routes;

                    for (const auto &route : handler.GetRoutes(name)) {
                        routes.emplace_back(std::string(route));
                    }

                    result.emplace_back(json::Builder{}.
                        StartDict().
                        Key("request_id").Value(id).
                        Key("buses").Value(routes).
                        EndDict().
                        Build()).AsDict();
                } catch (const std::out_of_range &) {
                    result.emplace_back(json::Builder{}.
                        StartDict().
                        Key("request_id").Value(id).
                        Key("buses").Value(json::Array{}).
                        EndDict().
                        Build()).AsDict();
                }
            }

            break;

        case TypeRequest::qMap:
            handler.RenderMap().Render(ss);
            result.emplace_back(json::Builder{}.
            StartDict().
                Key("request_id").Value(id).
                Key("map").Value(ss.str()).
                EndDict().
                Build()).AsDict();
            break;

        case TypeRequest::qPath:
            try {
                const auto &routing = handler.FindRoute(from, to);
                json::Array items;
                for (const auto &item : routing.items) {
                    std::visit([&items](const auto &item) { BuildRouteItem(items, item); }, item);
                }
                result.emplace_back(json::Builder{}.
                StartDict().
                    Key("request_id").Value(id).
                    Key("total_time").Value(routing.total_time.count()).
                    Key("items").Value(items).
                EndDict().
                Build());
            } catch (const std::exception &) {
                result.emplace_back(json::Builder{}.
                StartDict().
                    Key("request_id").Value(id).
                    Key("error_message").Value("not found").
                EndDict().
                Build());
            }
            break;
        default:
            // Недостижимая ветка
            __builtin_unreachable();
            break;
        }
    }
    json::Print(json::Document{result}, out);
}