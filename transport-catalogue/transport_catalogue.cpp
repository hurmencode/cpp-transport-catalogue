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
        stop_to_busname_[stop].insert(bus->name);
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
    inf.route_lengh = GetBusDistance(busname_to_bus_.at(bus_name));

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

double TransportCatalogue::GetBusDistance(const Bus* bus) const {
    double result = 0.;
    for(std::size_t i = 0; i< (bus->stops.size())-1; ++i){
        result += ComputeDistance(bus->stops[i]->coordinates, bus->stops[i+1]->coordinates);
    }
    return result;
}

std::unordered_set<std::string_view> TransportCatalogue::GetBusesOfStop(const Stop& stop) const {
    if(stop_to_busname_.count(&stop)==0) return {};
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