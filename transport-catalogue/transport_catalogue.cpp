#include "transport_catalogue.h"
#include <algorithm>
#include <iostream>

namespace catalogue{
void TransportCatalogue::AddStop(std::string_view stop_name, const Coordinates& coordinates){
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

void TransportCatalogue::AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops){
    Bus temp_bus;
    temp_bus.name = bus_name;

    for(const std::string_view stop : stops){
        temp_bus.stops.push_back(stopname_to_stop_.at(stop));
    }

    all_buses_.push_back(std::move(temp_bus));
    busname_to_bus_.insert({all_buses_.back().name,&all_buses_.back()});

    AddInfoRoute(bus_name, stops);

    FillStopnameToBus(&all_buses_.back());
}

void TransportCatalogue::AddInfoRoute(std::string_view bus_name, const std::vector<std::string_view>& stops){
    Info inf;
    inf.name = bus_name;

    std::unordered_set<const Stop*> uniq_stops; // можно так?

    for(const std::string_view stop : stops){
        uniq_stops.insert(stopname_to_stop_.at(stop));
    }

    inf.stops_on_route = stops.size();
    inf.unique_stops = uniq_stops.size();
    inf.route_lengh = GetBusDistAndCurvature(busname_to_bus_.at(bus_name)).lengh;
    inf.curv = GetBusDistAndCurvature(busname_to_bus_.at(bus_name)).curvature;

    all_info_route.push_back(std::move(inf));
    info_route.insert({all_info_route.back().name,&all_info_route.back()});
}

const Bus* TransportCatalogue::FindBus(std::string_view bus_name) const {
    auto result = busname_to_bus_.find(bus_name);
    if (result != nullptr){
        return result->second;
    }

    return nullptr;
}

void TransportCatalogue::SetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs, const int distance){
        stops_distances_[ {stop_lhs, stop_rhs} ] = distance;
}

 int TransportCatalogue::GetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs) const {
    auto lhs_rhs = stops_distances_.find( {stop_lhs, stop_rhs} );
    auto rhs_lhs = stops_distances_.find( {stop_rhs, stop_lhs} );

    if(lhs_rhs != stops_distances_.end()){
        return lhs_rhs->second;
    }else if (rhs_lhs != stops_distances_.end()){
        return rhs_lhs->second;
    }
    return 0;
}

LenghRoute TransportCatalogue::GetBusDistAndCurvature(const Bus* bus) const {
    double dist_by_coordinates = 0.;
    int distance_by_stops = 0;

    for(std::size_t i = 0; i < (bus->stops.size())-1; ++i){
        dist_by_coordinates += ComputeDistance(bus->stops[i]->coordinates,bus->stops[i+1]->coordinates);
        distance_by_stops += GetStopsDistance(bus->stops[i],bus->stops[i+1]);
    }
    return {distance_by_stops,distance_by_stops / dist_by_coordinates};
}

std::unordered_set<std::string_view> TransportCatalogue::GetBusesOfStop(const Stop& stop) const {
    auto result = stop_to_busname_.find(&stop);
    if(result == stop_to_busname_.end()){
        return {};
    }
    return result->second;
}

const Info* TransportCatalogue::GetInfoRoute(std::string_view request) const {
    auto result = info_route.find(request);
    if (result != info_route.end()){
        return result->second;
    }

    return nullptr;
}


}