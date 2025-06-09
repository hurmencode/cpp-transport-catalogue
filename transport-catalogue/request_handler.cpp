#include "request_handler.h"

const Info* RequestHandler::GetRouteInfo(std::string_view name) const {
    return db_.GetInfoRoute(name);
}

const std::set<std::string_view> RequestHandler::GetRoutes(const std::string_view stop_name) const {
    return db_.GetBusesOfStop(stop_name);
}

const Stop* RequestHandler::GetStop(std::string_view stop_name) const {
    return db_.FindStop(stop_name);
}

svg::Document RequestHandler::RenderMap() const {
    return renderer_.RenderSVG(db_.GetSortedAllNonEmptyRoutes(), db_.GetSortedAllNonEmptyStops());
}