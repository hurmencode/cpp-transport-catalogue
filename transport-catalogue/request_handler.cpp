#include "request_handler.h"

const Info* RequestHandler::GetRouteInfo(std::string_view name) const {
    return db_.GetInfoRoute(name);
}

const std::unordered_set<std::string_view> RequestHandler::GetRoutes(const std::string_view stop_name) const {
    auto stop = db_.FindStop(stop_name);
    return db_.GetBusesOfStop(*stop);
}

const Stop* RequestHandler::GetStop(std::string_view stop_name) const {
    return db_.FindStop(stop_name);
}

std::vector<const Bus*> RequestHandler::GetSortedAllNonEmptyRoutes() const {
    std::vector<const Bus*> ret;
    ret.reserve(db_.GetAllBuses().size());

    for (const auto &route : db_.GetAllBuses()){
        if (!route.stops.empty()) {
            ret.push_back(&route);
        }
    }

    std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->name < rhs->name; });
    return ret;
}

std::vector<const Stop*> RequestHandler::GetSortedAllNonEmptyStops() const {
    std::vector<const Stop*> ret;
    ret.reserve(db_.GetAllStops().size());

    for (const auto &stop : db_.GetAllStops()) {
        if (!stop.routes.empty()) {
            ret.push_back(&stop);
        }
    }

    std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->stop_name < rhs->stop_name; });
    return ret;
}

svg::Document RequestHandler::RenderMap() const {
    std::vector<const Bus*> non_empty_routes = GetSortedAllNonEmptyRoutes();
    std::vector<const Stop*> non_empty_stops = GetSortedAllNonEmptyStops();
    
    return renderer_.RenderSVG(non_empty_routes, non_empty_stops);
}