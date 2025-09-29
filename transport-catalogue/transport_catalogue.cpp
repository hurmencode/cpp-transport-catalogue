#include "transport_catalogue.h"
#include <algorithm>
#include <iostream>

namespace catalogue{
void TransportCatalogue::AddStop(std::string_view stop_name, const geo::Coordinates& coordinates){
    Stop temp_stop;
    temp_stop.stop_name = stop_name;
    temp_stop.coordinates = coordinates;
    all_stops_.push_back(std::move(temp_stop));

    stopname_to_stop_.insert({all_stops_.back().stop_name, &all_stops_.back()});
}

const Stop* TransportCatalogue::FindStop(std::string_view stop_name) const {
    auto result = stopname_to_stop_.find(stop_name);
    if (result != nullptr){
        return result->second;
    }
    return nullptr;
}

void TransportCatalogue::FillStopnameToBus(const Bus* bus){
    for(const Stop* stop: bus->stops){
        stop_to_busname_[stop].insert(bus->name);
    }
}

void TransportCatalogue::AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops, bool is_roundtrip){
    Bus temp_bus;
    temp_bus.name = bus_name;
    temp_bus.is_roundtrip = is_roundtrip;

    for(const std::string_view stop : stops){
        temp_bus.stops.push_back(stopname_to_stop_.at(stop));
    }

    all_buses_.push_back(std::move(temp_bus));

    for(const std::string_view stop : stops){
        auto *find_stop = stopname_to_stop_.at(stop);
        find_stop->routes.push_back(&all_buses_.back());
    }

    busname_to_bus_.insert({all_buses_.back().name,&all_buses_.back()});

    AddInfoRoute(bus_name, stops);

    FillStopnameToBus(&all_buses_.back());
}

size_t TransportCatalogue::UniqueStopsCount(std::string_view bus_number) const {
    std::unordered_set<const Stop*> uniq_stops;

    for(const auto& stop : busname_to_bus_.at(bus_number)->stops) {
        uniq_stops.insert(stopname_to_stop_.at(stop->stop_name));
    }

    return uniq_stops.size();
}

void TransportCatalogue::AddInfoRoute(std::string_view bus_name, const std::vector<std::string_view>& stops){
    Info inf;
    inf.name = bus_name;

    inf.stops_on_route = stops.size();
    inf.unique_stops = UniqueStopsCount(bus_name);

    auto route_inf = GetBusDistAndCurvature(busname_to_bus_.at(bus_name));

    inf.route_lengh = route_inf.lengh;
    inf.curv = route_inf.curvature;

    all_info_route_.push_back(std::move(inf));
    info_route_.insert({all_info_route_.back().name,&all_info_route_.back()});
}

const Bus* TransportCatalogue::FindBus(std::string_view bus_name) const {
    auto result = busname_to_bus_.find(bus_name);
    if (result != busname_to_bus_.end()){
        return result->second;
    }

    return nullptr;
}

void TransportCatalogue::SetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs, const int distance) {
        stops_distances_[ {stop_lhs, stop_rhs} ] = distance;
}

 int TransportCatalogue::GetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs) const {
    auto lhs_rhs = stops_distances_.find( {stop_lhs, stop_rhs} );
    auto rhs_lhs = stops_distances_.find( {stop_rhs, stop_lhs} );

    if(lhs_rhs != stops_distances_.end()){
        return lhs_rhs->second;
    }
    
    if (rhs_lhs != stops_distances_.end()){
        return rhs_lhs->second;
    }
    
    return 0;
}

LenghRoute TransportCatalogue::GetBusDistAndCurvature(const Bus* bus) const {
    double dist_by_coordinates = 0.;
    int distance_by_stops = 0;
    const size_t counter = (bus->stops.size())-1;

    for(std::size_t i = 0; i < counter; ++i){
        dist_by_coordinates += ComputeDistance(bus->stops[i]->coordinates,bus->stops[i+1]->coordinates);
        distance_by_stops += GetStopsDistance(bus->stops[i],bus->stops[i+1]);
    }
    return {distance_by_stops, distance_by_stops / dist_by_coordinates};
}

std::set<std::string_view> TransportCatalogue::GetBusesOfStop(const Stop& stop) const {
    auto result = stop_to_busname_.find(&stop);
    if(result == stop_to_busname_.end()){
        return {};
    }
    return result->second;
}

const Info* TransportCatalogue::GetInfoRoute(std::string_view request) const {
    auto result = info_route_.find(request);
    if (result != info_route_.end()){
        return result->second;
    }

    return nullptr;
}

std::vector<const Bus*> TransportCatalogue::GetAllNonEmptyRoutes() const {
    std::vector<const Bus*> ret;

    for (const auto &route : all_buses_){
        if (!route.stops.empty()) {
            ret.push_back(&route);
        }
    }

    // std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->name < rhs->name; });
    return ret;
}

std::vector<const Stop*> TransportCatalogue::GetAllNonEmptyStops() const {
    std::vector<const Stop*> ret;

    for (const auto &stop : all_stops_) {
        if (!stop.routes.empty()) {
            ret.push_back(&stop);
        }
    }

    // std::sort(ret.begin(), ret.end(), [](const auto lhs, const auto rhs) { return lhs->stop_name < rhs->stop_name; });
    return ret;
}

// const std::deque<Bus>& TransportCatalogue::GetAllBuses() const {
//     return all_buses_;
// }

// const std::deque<Stop>& TransportCatalogue::GetAllStops() const {
//     return all_stops_;
// }

}