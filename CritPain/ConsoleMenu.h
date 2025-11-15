#ifndef CONSOLEMENU_H
#define CONSOLEMENU_H

#include "AbstrFunc.h"
#include "AbstrCriterial.h"
#include "AbstrOptim.h"
#include <memory>
#include <vector>
#include <random>

struct OptimizationConfig {
    std::unique_ptr<AbstrFunc> function;
    std::vector<double> lower_bounds;
    std::vector<double> upper_bounds;
    std::unique_ptr<AbstrCriterial> criterial;
    std::vector<double> initial_point;
    double delta = 0.5;
    double grad_epsilon = 1e-8;
    int dimension = 2;
    bool use_random_search = true;
    int max_iterations = 1000;
};

class ConsoleMenu {
public:
    /**
     * @brief Главный метод запуска меню
     * @details Запускает основной цикл программы, отображает главное меню
     * и обрабатывает выбор пользователя
     */
    void run();

private:
    /**
     * @brief Отображает главное меню программы
     * @details Показывает доступные опции: запуск оптимизации, выход и т.д.
     */
    void showMainMenu();

    /**
     * @brief Запускает меню настройки оптимизации
     * @details Последовательно запрашивает у пользователя все параметры
     * для настройки задачи оптимизации
     */
    void runOptimizationMenu();

    /**
     * @brief Выбор целевой функции для оптимизации
     * @param config Конфигурация оптимизации, в которую будет записана выбранная функция
     * @details Показывает список доступных функций (например, сфера, Растригина и т.д.)
     * и позволяет пользователю выбрать одну из них
     */
    void selectFunction(OptimizationConfig& config);

    /**
     * @brief Настройка области поиска (домена)
     * @param config Конфигурация оптимизации для записи границ
     * @details Запрашивает у пользователя нижние и верхние границы для каждой координаты,
     * определяя таким образом допустимую область поиска D
     */
    void selectDomain(OptimizationConfig& config);

    /**
     * @brief Выбор критерия остановки алгоритма
     * @param config Конфигурация для записи выбранного критерия
     * @details Предлагает различные критерии: максимальное число итераций,
     * достижение целевого значения, норма градиента и т.д.
     */
    void selectCriterial(OptimizationConfig& config);

    /**
     * @brief Выбор начальной точки для алгоритма
     * @param config Конфигурация для записи начальной точки
     * @details Позволяет пользователю вручную ввести начальную точку
     * или сгенерировать случайную в пределах домена
     */
    void selectInitialPoint(OptimizationConfig& config);

    /**
     * @brief Выбор метода оптимизации
     * @param config Конфигурация для записи выбранного метода
     * @details Предлагает доступные алгоритмы: случайный поиск, градиентный спуск,
     * метод сопряженных градиентов и т.д.
     */
    void selectMethod(OptimizationConfig& config);

    /**
     * @brief Запуск процесса оптимизации с заданной конфигурацией
     * @param config Конфигурация оптимизации со всеми параметрами
     * @details Создает объект оптимизатора, запускает алгоритм
     * и обрабатывает результаты
     */
    void runOptimization(const OptimizationConfig& config);

    /**
     * @brief Отображение результатов оптимизации
     * @param result Результат работы алгоритма (точка, значение, итерации)
     * @param config Исходная конфигурация для дополнительной информации
     * @details Красиво форматирует и выводит найденный минимум,
     * значение функции, число итераций и статус завершения
     */
    void showResults(const AbstrOptim::Result& result, const OptimizationConfig& config);

    /**
     * @brief Форматированный вывод точки в консоль
     * @param point Вектор координат точки
     * @details Выводит точку в читаемом формате: (x1, x2, ..., xn)
     */
    void printPoint(const std::vector<double>& point);

    /**
     * @brief Проверка принадлежности точки домену
     * @param point Проверяемая точка
     * @param lower_bounds Вектор нижних границ
     * @param upper_bounds Вектор верхних границ
     * @return true если точка находится в домене, false в противном случае
     * @details Проверяет, что каждая координата точки удовлетворяет ограничениям:
     * lower_bounds[i] ≤ point[i] ≤ upper_bounds[i] для всех i
     */
    bool isPointInDomain(const std::vector<double>& point,
        const std::vector<double>& lower_bounds,
        const std::vector<double>& upper_bounds) const;
};
#endif