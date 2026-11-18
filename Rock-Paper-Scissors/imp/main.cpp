#include <unordered_map>
#include <vector>

// Коды фигур:
constexpr int ROCK = 1; // Камень
constexpr int PAPER = 2; // Бумага
constexpr int SCISSORS = 3; // Ножницы

using Key = std::pair<int, int>;
enum class Result { Win = 1, Lose = 2, Draw = 3 };

struct PairHash {
    std::size_t operator()(const std::pair<int, int>& k) const {
        return std::hash<int>{}(k.first) ^ (std::hash<int>{}(k.second) << 1);
    }
};

std::unordered_map<Key, Result, PairHash> GAME_RULES = {
    {{ROCK,     ROCK},     Result::Draw},
    {{ROCK,     PAPER},    Result::Lose},
    {{ROCK,     SCISSORS}, Result::Win},

    {{PAPER,    ROCK},     Result::Win},
    {{PAPER,    PAPER},    Result::Draw},
    {{PAPER,    SCISSORS}, Result::Lose},

    {{SCISSORS, ROCK},     Result::Lose},
    {{SCISSORS, PAPER},    Result::Win},
    {{SCISSORS, SCISSORS}, Result::Draw},
};

class Player
{
public:
    Player() = default;

    void Reset()
    {
        myChoice = 0;
        gameRound = 1;
        opponentChoicesHistory.clear();
        myChoicesHistory.clear();
    }

    int GetChoice(int previousOpponentChoice)
    {
        if (gameRound == 1)
        {
            myChoice = ROCK;
        }
        else if (gameRound == 2)
        {
            opponentChoicesHistory.push_back(previousOpponentChoice);
            Result lastGameResult = GAME_RULES.at({
                myChoicesHistory.back(),
                previousOpponentChoice
            });

            if (lastGameResult == Result::Draw) { myChoice = PAPER; }
            else if (lastGameResult == Result::Lose) { myChoice = SCISSORS; }
            else { myChoice = PAPER; }
        }
        else
        {
            opponentChoicesHistory.push_back(previousOpponentChoice);
            //дальше думаем
        }

        myChoicesHistory.push_back(myChoice);
        ++gameRound;
        return myChoice;
    }

private:
    int myChoice = 0;
    int gameRound = 1;
    std::vector<int> opponentChoicesHistory = {};
    std::vector<int> myChoicesHistory = {};
};


class Game
{
public:
    Game() = default;

    void SetParameters(int setCount, int winsPerSet)
    {
        setCount_   = setCount;
        winsPerSet_ = winsPerSet;
        shortSet_   = (winsPerSet <= 2);
    }

    void Start()
    {
        player_ = Player();
    }

    int Choose(int previousOpponentChoice)
    {
        return player_.GetChoice(previousOpponentChoice);
    }

    void End()
    {
        // непон зачем ну ладно
    }

private:
    int setCount_   = 3;
    int winsPerSet_ = 3;
    bool shortSet_  = false;

    Player player_;
};


namespace { Game g_game; }

void setParameters(int setCount, int winsPerSet) {
    g_game.SetParameters(setCount, winsPerSet);
}

void onGameStart() {
    g_game.Start();
}

int choose(int previousOpponentChoice) {
    return g_game.Choose(previousOpponentChoice);
}

void onGameEnd() {
    g_game.End();
}