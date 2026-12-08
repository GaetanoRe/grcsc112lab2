#include <pthread.h>
/*
 * CSC112 Lab 2: Hofstra Bus System
 * Student starter file
 */

struct station {
    int available_seats;
    int waiting_students;
    int next_ticket;
    int next_student;
    pthread_mutex_t lock;
    pthread_cond_t bus_arrive_cond;
    pthread_cond_t bus_loaded_cond;
};

void station_init(struct station *station)
{
    station->waiting_students = 0;
    station->available_seats = 0;
    station->next_ticket = 1;
    station->next_student = 1;
    pthread_mutex_init(&station->lock, NULL);
    pthread_cond_init(&station->bus_arrive_cond, NULL);
    pthread_cond_init(&station->bus_loaded_cond, NULL);
}

void station_load_bus(struct station *station, int count)
{
    pthread_mutex_lock(&station->lock); // The bus is accessing the station's data at the moment
    station->available_seats = count; // The current bus has the amount of seats from the parameter

    pthread_cond_broadcast(&station->bus_arrive_cond); // Wake the students, the bus has arrived
    
    // Sleep until the bus has no seats available or there are no more students waiting
    while(station->available_seats > 0 && station->waiting_students > 0){ 
        pthread_cond_wait(&station->bus_loaded_cond, &station->lock); 
    }

    
    station->available_seats = 0; // Once the bus is loaded, it leaves, hence the amount of available seats is 0.
    pthread_mutex_unlock(&station->lock); // Stop accessing the station's data, let any thread waiting on the station to access it
}

int station_wait_for_bus(struct station *station, int myticket)
{
    pthread_mutex_lock(&station->lock); // The student is accessing the station's data
    station->waiting_students++; // The student is among the waiting students

    // While the bus has no seats available or the student is not next in line to ride the bus, sleep until awoken
    while(station->available_seats == 0 || myticket != station->next_ticket){
        pthread_cond_wait(&station->bus_arrive_cond, &station->lock);

    }

    
    station->waiting_students--; // The student boards the bus, so remove them from the count
    station->available_seats--; // The student has boarded, there is one less seat
    int myturn = station->next_student; // Get the student's boarding postion.
    

    
    pthread_cond_broadcast(&station->bus_loaded_cond); // Signal the bus that it has an additional student
    station->next_student++; // Increment to the next boarding position
    station->next_ticket++; // The line moves up by one
    pthread_cond_broadcast(&station->bus_arrive_cond); // Wake up the next student in line
    pthread_mutex_unlock(&station->lock); // Stop checking the station's data, let any thread waiting on the station access it

    return myturn;
}
