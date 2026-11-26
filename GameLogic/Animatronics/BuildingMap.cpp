#include "pch.h"
#include "BuildingMap.h"

#include <queue>

BuildingMap::BuildingMap()
    : neighbors_{
          {ERoom::Stage,        {ERoom::DiningArea}},
          {ERoom::DiningArea,   {ERoom::Stage, ERoom::Backstage, ERoom::Kitchen, ERoom::Restrooms}},
          {ERoom::Backstage,    {ERoom::DiningArea, ERoom::SupplyCloset, ERoom::LeftHall}},
          {ERoom::SupplyCloset, {ERoom::Backstage, ERoom::LeftHall}},
          {ERoom::Kitchen,      {ERoom::DiningArea, ERoom::RightHall}},
          {ERoom::Restrooms,    {ERoom::DiningArea, ERoom::RightHall}},
          {ERoom::LeftHall,     {ERoom::Backstage, ERoom::SupplyCloset, ERoom::LeftDoor}},
          {ERoom::RightHall,    {ERoom::Kitchen, ERoom::Restrooms, ERoom::RightDoor}},
          {ERoom::LeftDoor,     {ERoom::LeftHall}},
          {ERoom::RightDoor,    {ERoom::RightHall}} }
          , cameras_{
                {ERoom::Stage,        ECamera::Stage},
                {ERoom::DiningArea,   ECamera::DiningArea},
                {ERoom::Backstage,    ECamera::Backstage},
                {ERoom::SupplyCloset, ECamera::SupplyCloset},
                {ERoom::Kitchen,      ECamera::Kitchen},
                {ERoom::Restrooms,    ECamera::Restrooms},
                {ERoom::LeftHall,     ECamera::LeftHall},
                {ERoom::RightHall,    ECamera::RightHall} }
{
}

ERoom BuildingMap::getStartRoom() const
{
    return ERoom::Stage;
}

const std::vector<ERoom>& BuildingMap::getNeighbors(ERoom room) const
{
    return neighbors_.at(room);
}

std::optional<ECamera> BuildingMap::getCamera(ERoom room) const
{
    const auto cameraIterator = cameras_.find(room);
    if (cameraIterator == cameras_.end())
    {
        return std::nullopt;
    }
    return cameraIterator->second;
}

std::optional<int> BuildingMap::getDistance(ERoom from, ERoom to) const
{
    std::unordered_map<ERoom, int> distances{ {from, 0} };
    std::queue<ERoom> roomsToVisit;
    roomsToVisit.push(from);

    while (!roomsToVisit.empty())
    {
        const ERoom currentRoom = roomsToVisit.front();
        roomsToVisit.pop();

        if (currentRoom == to)
        {
            return distances.at(currentRoom);
        }

        for (const ERoom neighbor : getNeighbors(currentRoom))
        {
            if (distances.find(neighbor) == distances.end())
            {
                distances[neighbor] = distances.at(currentRoom) + 1;
                roomsToVisit.push(neighbor);
            }
        }
    }
    return std::nullopt;


}

std::vector<ERoom> BuildingMap::getNeighborsCloserTo(ERoom from, ERoom target) const
{
    std::vector<ERoom> closerNeighbors;

    const std::optional<int> currentDistance = getDistance(from, target);
    if (!currentDistance.has_value())
    {
        return closerNeighbors;
    }

    for (const ERoom neighbor : getNeighbors(from))
    {
        const std::optional<int> neighborDistance = getDistance(neighbor, target);
        if (neighborDistance.has_value() && *neighborDistance < *currentDistance)
        {
            closerNeighbors.push_back(neighbor);
        }
    }
    return closerNeighbors;
}

bool BuildingMap::isRoomWatched(ERoom room, std::optional<ECamera> watchedCamera) const
{
    return watchedCamera.has_value() && getCamera(room) == watchedCamera;
}