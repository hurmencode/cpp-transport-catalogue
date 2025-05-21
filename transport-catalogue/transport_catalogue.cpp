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
    stop_to_busname_[&all_stops_.back()]={};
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
        stop_to_busname_.at(stop).insert(bus->name);
    }
}

void TransportCatalogue::AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops){
    Bus temp_bus;
    Info inf;
    temp_bus.name = bus_name;
    inf.name = bus_name;
    std::unordered_set<const Stop*> uniq_stops; // можно так?

    for(const std::string_view& stop : stops){
        temp_bus.stops.push_back(stopname_to_stop_.at(stop));
        uniq_stops.insert(stopname_to_stop_.at(stop));
    }

    all_buses_.push_back(std::move(temp_bus));
    busname_to_bus_.insert({all_buses_.back().name,&all_buses_.back()});

    inf.stops_on_route = stops.size();
    inf.unique_stops = uniq_stops.size();
    inf.route_lengh = GetBusDistAndCurvature(busname_to_bus_.at(bus_name)).first;
    inf.curv = GetBusDistAndCurvature(busname_to_bus_.at(bus_name)).second;

    all_info_ruote.push_back(std::move(inf));
    info_route.insert({all_info_ruote.back().name,&all_info_ruote.back()});

    FillStopnameToBus(&all_buses_.back());
}

const Bus* TransportCatalogue::FindBus(std::string_view bus_name) const {
    auto result = busname_to_bus_.find(bus_name);
    if (result != nullptr){
        return result->second;
    }

    return nullptr;
}

void TransportCatalogue::SetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs, const int distance){
        stops_distances_[{stop_lhs,stop_rhs}]=distance;
}

 int TransportCatalogue::GetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs) const {
        if(stops_distances_.find({stop_lhs,stop_rhs}) != nullptr){
            return stops_distances_.at({stop_lhs,stop_rhs});
        }else if (stops_distances_.find({stop_rhs,stop_lhs}) != nullptr){
            return stops_distances_.at({stop_rhs,stop_lhs});
        }
        return 0;
}

std::pair<int,double> TransportCatalogue::GetBusDistAndCurvature(const Bus* bus) const {
    double dist_by_coordinates = 0.;
    int distance_by_stops = 0;

    for(std::size_t i = 0; i< (bus->stops.size())-1; ++i){
        dist_by_coordinates += ComputeDistance(bus->stops[i]->coordinates,bus->stops[i+1]->coordinates);
        distance_by_stops += GetStopsDistance(bus->stops[i],bus->stops[i+1]);
    }
    return {distance_by_stops,distance_by_stops/dist_by_coordinates};
}

std::set<std::string_view> TransportCatalogue::GetBusesOfStop(const Stop& stop) const {
    if(stop_to_busname_.find(&stop) == nullptr) return {};
    return stop_to_busname_.at(&stop);
}

const Info* TransportCatalogue::GetInfoRoute(std::string_view request) const {
    auto result = info_route.find(request);
    if (result != nullptr){
        return result->second;
    }

    return nullptr;
}


}