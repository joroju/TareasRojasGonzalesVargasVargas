#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>
#include <gpiod.hpp>
#include <exception>

const unsigned int PULSADOR = 22;
const unsigned int LED = 23;

void escribirArchivo() {
    std::ofstream archivo;

    archivo.exceptions(std::ios::failbit | std::ios::badbit);
    archivo.open("numeros_paralelo_gpio.txt");

    for (int i = 0; i <= 100; i++) {
        archivo << i << std::endl;

        if (i < 100) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(100));
        }
    }

    archivo.close();
}

void imprimirNumeros() {
    for (int i = 0; i <= 100; i++) {
        std::cout << i << std::endl;

        if (i < 100) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(100));
        }
    }
}

void esperarInicio(gpiod::line_request& gpio) {

    // Esperar que el pulsador este liberado
    while (gpio.get_value(PULSADOR) ==
           gpiod::line::value::ACTIVE) {

        std::this_thread::sleep_for(
            std::chrono::milliseconds(10));
    }

    // Esperar una pulsacion estable
    while (true) {
        if (gpio.get_value(PULSADOR) ==
            gpiod::line::value::ACTIVE) {

            std::this_thread::sleep_for(
                std::chrono::milliseconds(30));

            if (gpio.get_value(PULSADOR) ==
                gpiod::line::value::ACTIVE) {
                return;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(10));
    }
}

int main() {
    try {
        gpiod::chip chip("/dev/gpiochip0");

        // Configurar entrada
        gpiod::line_settings entrada;

        entrada.set_direction(gpiod::line::direction::INPUT);
        entrada.set_bias(gpiod::line::bias::PULL_UP);
        entrada.set_active_low(true);

        // Configurar salida
        gpiod::line_settings salida;

        salida.set_direction(gpiod::line::direction::OUTPUT);
        salida.set_output_value(gpiod::line::value::INACTIVE);

        // Solicitar control de los GPIO
        auto gpio = chip.prepare_request()
            .set_consumer("Tarea2-Paralelo")
            .add_line_settings(PULSADOR, entrada)
            .add_line_settings(LED, salida)
            .do_request();

        std::cout << "MODO PARALELO" << std::endl;
        std::cout << "Esperando pulsador..." << std::endl;

        esperarInicio(gpio);

        std::cout << "Ejecucion iniciada." << std::endl;

        // Variables para almacenar errores de los hilos
        std::exception_ptr error1;
        std::exception_ptr error2;

        std::thread hilo1;
        std::thread hilo2;

        // Inicio del cronometro
        auto inicio = std::chrono::steady_clock::now();

        // Crear ambos hilos
        try {
            hilo1 = std::thread([&error1]() {
                try {
                    escribirArchivo();
                } catch (...) {
                    error1 = std::current_exception();
                }
            });

            hilo2 = std::thread([&error2]() {
                try {
                    imprimirNumeros();
                } catch (...) {
                    error2 = std::current_exception();
                }
            });

        } catch (...) {
            if (hilo1.joinable()) {
                hilo1.join();
            }

            if (hilo2.joinable()) {
                hilo2.join();
            }

            throw;
        }

        // Esperar la finalizacion de ambos hilos
        hilo1.join();
        hilo2.join();

        // Fin del cronometro
        auto fin = std::chrono::steady_clock::now();

        // Comprobar errores de los hilos
        if (error1) {
            std::rethrow_exception(error1);
        }

        if (error2) {
            std::rethrow_exception(error2);
        }

        std::chrono::duration<double> tiempo = fin - inicio;

        // Indicar finalizacion mediante LED
        gpio.set_value(LED, gpiod::line::value::ACTIVE);

        std::cout << "Ejecucion finalizada." << std::endl;

        std::cout << "Tiempo total: "
                  << tiempo.count()
                  << " segundos" << std::endl;

        std::cout << "Presione Enter para apagar el LED."
                  << std::endl;

        std::cin.get();

        gpio.set_value(LED, gpiod::line::value::INACTIVE);

    } catch (const std::exception& error) {
        std::cerr << "Error: "
                  << error.what() << std::endl;

        return 1;
    }

    return 0;
}
