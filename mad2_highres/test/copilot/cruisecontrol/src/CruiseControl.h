// CruiseControl is a state machein with states: Off, On, Set
// Finite state machine with states: Off, Active, Standby
//
// Intial state: Standby
//
// Events: Set, Resume, Brake
//
// Transition table
// State		Event		Next State
// Off			Set			Active
// Active       Brake       Standby
// Standby     Resume      Active

// enum class for states
enum class State
{
    Off,
    Active,
    Standby
};

// class for state machine
class CruiseControl
{
public:
    CruiseControl()
    {
        m_state = State::Off;
    }

    void Set()
    {
        if (m_state == State::Off)
        {
            m_state = State::Active;
        }
    }
    
    void Resume()
    {
        if (m_state == State::Standby)
        {
            m_state = State::Active;
        }
    }

    void Brake()
    {
        if (m_state == State::Active)
        {
            m_state = State::Standby;
        }
    }
    
    State GetState() const { return m_state;}

    void SetState(State state) { m_state = state; }
private:
    State m_state;
};
