#ifndef ABSTRCRITERIAL_H
#define ABSTRCRITERIAL_H

#include <vector>
#include <memory> 
#include <string>

class AbstrOptim;
/**
 * @brief Абстрактный базовый класс для критериев остановки оптимизации
 *
 * Определяет интерфейс для всех критериев остановки, используемых в методах оптимизации.
 * Каждый критерий проверяет определенное условие для прекращения итерационного процесса.
 *
 * @note Класс является абстрактным и требует реализации в производных классах
 * @see CriterialMaxIter, CriterialFunctionChange, CriterialPointChange, CriterialGradientNorm
 */
class AbstrCriterial {
protected:
    const AbstrOptim* optimizer;  ///< Указатель на оптимизатор для доступа к дополнительным данным

public:
    /**
     * @brief Конструктор критерия остановки
     * @param opt Указатель на оптимизатор, который будет использовать данный критерий
     */
    AbstrCriterial(const AbstrOptim* opt);

    /**
     * @brief Виртуальный деструктор для корректного удаления производных классов
     */
    virtual ~AbstrCriterial() = default;

    /**
     * @brief Проверяет условие остановки оптимизации
     *
     * Основной метод, который вызывается на каждой итерации оптимизатора для проверки
     * выполнения критерия остановки.
     *
     * @param current_point Текущее приближение точки минимума
     * @param current_value Значение целевой функции в текущей точке
     * @param current_iteration Номер текущей итерации оптимизации
     * @return true если критерий остановки выполнен, false если оптимизация должна продолжиться
     *
     * @note Метод является константным, но может использовать mutable поля для хранения состояния
     */
    virtual bool isSatisfied(const std::vector<double>& current_point,
        double current_value,
        int current_iteration) const = 0;

    /**
     * @brief Возвращает читаемое имя критерия остановки
     *
     * Используется для отображения информации о выбранном критерии в пользовательском интерфейсе
     * и выводе результатов работы программы.
     *
     * @return Строка с описанием критерия остановки
     *
     * @examples
     * - "Max Iterations: 1000"
     * - "Function Change < 1e-6"
     * - "Gradient Norm < 1e-8"
     */
    virtual std::string getName() const = 0;

    /**
     * @brief Создает копию объекта критерия остановки
     *
     * Реализует паттерн Prototype для безопасного копирования полиморфных объектов.
     * Необходим для передачи копий критериев между различными оптимизаторами.
     *
     * @return unique_ptr на новый объект-копию текущего критерия
     *
     * @note Каждый производный класс должен реализовать этот метод,
     * возвращая указатель на объект своего типа
     *
     * @see std::unique_ptr
     */
    virtual std::unique_ptr<AbstrCriterial> clone() const = 0;
};

class CriterialMaxIter : public AbstrCriterial {
private:
    int max_iterations;
public:
    CriterialMaxIter(const AbstrOptim* opt, int max_iter);
    bool isSatisfied(const std::vector<double>& current_point, double current_value, int current_iteration) const override;
    std::string getName() const override;
    std::unique_ptr<AbstrCriterial> clone() const override;
};

class CriterialLastImprovement : public AbstrCriterial {
private:
    int max_iterations_without_improvement;
    mutable int last_improvement_iteration;
    mutable double best_value_so_far; // Kучшее найденное значение функции
    mutable bool first_call;

public:
    CriterialLastImprovement(const AbstrOptim* opt, int max_iter_no_imp);
    bool isSatisfied(const std::vector<double>& current_point, double current_value, int current_iteration) const override;
    std::string getName() const override;
    std::unique_ptr<AbstrCriterial> clone() const override;
};

class CriterialFunctionChange : public AbstrCriterial {
private:
    double epsilon;
    mutable double previous_value;
    mutable bool first_call;

public:
    CriterialFunctionChange(const AbstrOptim* opt, double eps);
    bool isSatisfied(const std::vector<double>& current_point, double current_value, int current_iteration) const override;
    std::string getName() const override;
    std::unique_ptr<AbstrCriterial> clone() const override;
};

class CriterialGradientNorm : public AbstrCriterial {
private:
    double epsilon;
    mutable bool first_call;

public:
    CriterialGradientNorm(const AbstrOptim* opt, double eps);
    bool isSatisfied(const std::vector<double>& current_point, double current_value, int current_iteration) const override;
    std::string getName() const override;
    std::unique_ptr<AbstrCriterial> clone() const override;
};

class CriterialPointChange : public AbstrCriterial {
private:
    double epsilon;
    mutable std::vector<double> previous_point;
    mutable bool first_call;

public:
    CriterialPointChange(const AbstrOptim* opt, double eps);
    bool isSatisfied(const std::vector<double>& current_point, double current_value, int current_iteration) const override;
    std::string getName() const override;
    std::unique_ptr<AbstrCriterial> clone() const override;
};

#endif