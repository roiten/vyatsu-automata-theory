
#include <vector>
#include <array>
#include <unordered_map>
#include <utility>
#include <functional>

// Коды фигур:
constexpr int ROCK = 1; // Камень
constexpr int PAPER = 2; // Бумага
constexpr int SCISSORS = 3; // Ножницы

// Параметры алгоритма
constexpr int PATTERN_LENGTH = 2;
constexpr int LOSS_LIMIT = 5;
constexpr int DRAW_LIMIT = 5;

// Исходы раунда для бота
enum class Result
{
    Win,
    Draw,
    Lose
};

// Кортеж в таблице истории игр
struct Round
{
    int myChoice;  // МХ
    int opponentChoice; // ХС
    Result result;  // РЕЗ
};


using Key = std::pair<int, int>;

struct PairHash
{
    std::size_t operator()(const Key& k) const
    {
        return std::hash<int>{}(k.first) ^ (std::hash<int>{}(k.second) << 1);
    }
};

class Player
{
    public:
        Player()
        {
            Reset();
        }


        void Reset()
        {
            history_.clear();
            roundNumber_ = 1;
            myChoice_ = 0;
            strategy_ = 0;
            lossCount_ = 0;
            drawCount_ = 0;
        }

        int GetChoice(int previousOpponentChoice)
        {
            // Обработка предыдущего раунда.
            // При первом вызове предыдущего раунда нет.
            if (roundNumber_ > 1)
            {
                ProcessPreviousRound(previousOpponentChoice);
            }

            // Первые три хода фиксированные.
            if (roundNumber_ <= Rules::OPENING_CHOICES.size())
            {
                myChoice_ = Rules::OPENING_CHOICES[roundNumber_ - 1];
            }
            else
            {
                myChoice_ = SelectNextChoice();
            }

            ++roundNumber_;

            return myChoice_;
        }

    private:
        // Правила игры
        struct Rules
        {
            inline static const std::unordered_map<Key, Result, PairHash> GAME_RULES =
            {
                {{ROCK,     ROCK},     Result::Draw},
                {{ROCK,     PAPER},    Result::Lose},
                {{ROCK,     SCISSORS}, Result::Win},

                {{PAPER,    ROCK},     Result::Win},
                {{PAPER,    PAPER},    Result::Draw},
                {{PAPER,    SCISSORS}, Result::Lose},

                {{SCISSORS, ROCK},     Result::Lose},
                {{SCISSORS, PAPER},    Result::Win},
                {{SCISSORS, SCISSORS}, Result::Draw}
            };

            inline static const std::unordered_map<Key, int, PairHash> STRATEGY_RULES =
            {
                {{0, ROCK},     PAPER},
                {{0, SCISSORS}, ROCK},
                {{0, PAPER},    SCISSORS},

                {{1, ROCK},     ROCK},
                {{1, SCISSORS}, SCISSORS},
                {{1, PAPER},    PAPER}
            };

            inline static const std::unordered_map<int, int> CYCLIC_RULES =
            {
                {ROCK,     SCISSORS},
                {SCISSORS, PAPER},
                {PAPER,    ROCK}
            };

            inline static constexpr std::array<int, 3> OPENING_CHOICES =
            {
                ROCK,
                SCISSORS,
                PAPER
            };

        };

        // Определение результата раунда
        static Result GetResult(int myChoice, int opponentChoice)
        {
            return Rules::GAME_RULES.at({myChoice, opponentChoice});
        }

    private:
        // История завершённых раундов
        std::vector<Round> history_;
        // Номер раунда
        int roundNumber_ = 1;
        // Мой ход
        int myChoice_ = 0;

        // СП (счётчик поражений подряд)
        int lossCount_ = 0;

        // СН (счётчик ничьих подряд)
        int drawCount_ = 0;

        // С – активная стратегия
        // 0 - стратегия 1
        // 1 - стратегия 2
        int strategy_ = 0;


        // Обработка предыдущего завершённого раунда
        void ProcessPreviousRound(int opponentChoice)
        {
            Result result = GetResult(
                myChoice_,
                opponentChoice
            );

            // Обновление истории
            history_.push_back({
                myChoice_,
                opponentChoice,
                result
            });

            // Обновление счётчиков
            if (result == Result::Lose)
            {
                ++lossCount_;
                drawCount_ = 0;
            }
            else if (result == Result::Draw)
            {
                ++drawCount_;
                lossCount_ = 0;
            }
            else // В БСА не так, идея пришла во время реализации
            {
                lossCount_ = 0;
                drawCount_ = 0;
            }

            // Проверка условий смены стратегии
            if (lossCount_ == LOSS_LIMIT || drawCount_ == DRAW_LIMIT)
            {
                ChangeStrategy();
            }
        }


        // Cмена активной стратегии
        void ChangeStrategy()
        {
            strategy_ = 1 - strategy_;
            lossCount_ = 0;
            drawCount_ = 0;
        }


        // Сравнение двух раундов
        static bool IsEqual(const Round& first, const Round& second)
        {
            return first.myChoice == second.myChoice &&
                   first.opponentChoice == second.opponentChoice &&
                   first.result == second.result;
        }


        // Поиск паттерна из двух последних раундов.
        // Возвращает СХС или 0, если паттерн не найден.
        int FindPattern() const
        {
            const int size = static_cast<int>(history_.size());

            if (size < PATTERN_LENGTH * 2 + 1)
                return 0;

            // Два последних завершённых раунда.
            const Round& lastFirst = history_[size - 2];
            const Round& lastSecond = history_[size - 1];

            // Поиск аналогичной последовательности
            // в более ранней истории
            for (int i = size - PATTERN_LENGTH - 3; i >= 0; --i)
            {
                if (IsEqual(history_[i], lastFirst) &&
                    IsEqual(history_[i + 1], lastSecond))
                {
                    // ХС следующего раунда после найденного паттерна.
                    return history_[i + PATTERN_LENGTH].opponentChoice;
                }
            }

            // Совпадений нет.
            return 0;
        }


        // Определение КХ по активной стратегии.
        int GetCounterChoice(int predictedChoice) const
        {
            return Rules::STRATEGY_RULES.at({strategy_, predictedChoice});
        }


        // Циклический выбор (таблица 3):
        int GetNextCyclicChoice(int previousChoice) const
        {
            return Rules::CYCLIC_RULES.at(previousChoice);
        }


        // Определение следующего МХ
        int SelectNextChoice() const
        {
            // Поиск паттерна
            int predictedChoice = FindPattern();

            // Паттерн найден
            if (predictedChoice != 0)
            {
                // Определяем контрход по активной стратегии
                return GetCounterChoice(predictedChoice);
            }

            // Паттерн не найден, анализируем результат последнего раунда
            const Round& lastRound = history_.back();

            if (lastRound.result == Result::Win)
            {
                // После победы сохраняем предыдущий МХ.
                return myChoice_;
            }

            // После поражения или ничьей
            // выбираем следующий ход по циклу.
            return GetNextCyclicChoice(myChoice_);
        }
};


class Game
{
public:

    void SetParameters(int setCount, int winsPerSet)
    {
        setCount_ = setCount;
        winsPerSet_ = winsPerSet;
    }


    void Start()
    {
        player_.Reset();
    }


    int Choose(int previousOpponentChoice)
    {
        return player_.GetChoice(previousOpponentChoice);
    }


    void End()
    {
        // TODO: добавить консольный вывод
    }


private:
    int setCount_ = 3;
    int winsPerSet_ = 3;

    Player player_;
};


// Экземпляр игры для сервера
namespace
{
    Game game;
}

void setParameters(int setCount, int winsPerSet)
{
    game.SetParameters(setCount, winsPerSet);
}

void onGameStart()
{
    game.Start();
}

int choose(int previousOpponentChoice)
{
    return game.Choose(previousOpponentChoice);
}

void onGameEnd()
{
    game.End();
}
