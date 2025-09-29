#include "request_handler.h"

const Info* RequestHandler::GetRouteInfo(std::string_view name) const {
    return db_.GetInfoRoute(name);
}

const std::set<std::string_view> RequestHandler::GetRoutes(const std::string_view stop_name) const {
    auto stop = db_.FindStop(stop_name);

    return db_.GetBusesOfStop(*stop);
}

const Stop* RequestHandler::GetStop(std::string_view stop_name) const {
    return db_.FindStop(stop_name);
}

std::vector<const Bus*> RequestHandler::SortedAllNonEmptyRoutes() const {
    std::vector<const Bus*> ret;
    
    ret = db_.GetAllNonEmptyRoutes();

    std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->name < rhs->name; });
    return ret;
}

std::vector<const Stop*> RequestHandler::SortedAllNonEmptyStops() const {
    std::vector<const Stop*> ret;
    
    ret = db_.GetAllNonEmptyStops();

    std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->stop_name < rhs->stop_name; });
    return ret;
}

svg::Document RequestHandler::RenderMap() const {
    std::vector<const Bus*> non_empty_routes = SortedAllNonEmptyRoutes();
    std::vector<const Stop*> non_empty_stops = SortedAllNonEmptyStops();
    
    return renderer_.RenderSVG(non_empty_routes, non_empty_stops);
}

router::RouteInfo RequestHandler::FindRoute(std::string_view from, std::string_view to) const {
    return router_.FindRoute(from, to);
}