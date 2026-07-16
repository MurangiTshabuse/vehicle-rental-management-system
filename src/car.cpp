#include "car.h"

Car::Car() : Vehicle()
{
    numberOfDoors = 0;
    numberOfSeats = 0;
}

Car::Car(QString id, QString brand, QString model, double pricePerDay, bool isRented,
         int numberOfDoors, int numberOfSeats)
    : Vehicle(id, brand, model, pricePerDay, isRented)
{
    this->numberOfDoors = numberOfDoors;
    this->numberOfSeats = numberOfSeats;
}

int Car::getNumberOfDoors() const
{
    return numberOfDoors;
}

int Car::getNumberOfSeats() const
{
    return numberOfSeats;
}

void Car::setNumberOfDoors(int numberOfDoors)
{
    this->numberOfDoors = numberOfDoors;
}

void Car::setNumberOfSeats(int numberOfSeats)
{
    this->numberOfSeats = numberOfSeats;
}

QString Car::typeName() const
{
    return "Car";
}

QString Car::toDisplayString() const
{
    return Vehicle::toDisplayString() +
           " | Type: Car" +
           " | Doors: " + QString::number(numberOfDoors) +
           " | Seats: " + QString::number(numberOfSeats);
}

QString Car::toFileString() const
{
    return "Car|" +
           getId() + "|" +
           getBrand() + "|" +
           getModel() + "|" +
           QString::number(getPricePerDay()) + "|" +
           QString::number(getIsRented()) + "|" +
           QString::number(numberOfDoors) + "|" +
           QString::number(numberOfSeats);
}