class Callable {
/*
    - function signature
        - number and type of parameters
        - return type
        - cv/ reference (e.g. const, reference) * for class member function
    - NOT function signature
        - lambda capture list
        - function name, .etc.
*/
public:
    /* memmber strucct */
    struct Base { // interface
        Base() = default;
        virtual ~Base() = default;
        virtual void call() = 0;
        virtual Base* clone() = 0;
    };

    template <typename T>
    struct Derived : public Base{
    public:
        Derived() = default;
        Derived(T callable) : m_callable(callable) {};
        
        void call() override {
            m_callable();
        }

        T* clone () const override {
            return new Derived<T>(m_callable);
        }

    private:
        T m_callable;
    };

    /* constructors */
    Callable() = default; // default constructor
    
    Callable(const Callable& other) { // copy constructor
        if (other.m_ptr) {
            m_ptr = other.m_ptr->clone();
        }
    }
    
    template <typename F>
    Callable(F callable) { // ctor
        m_ptr = new Derived<F>(callable);
    }

    ~Callable() { // destructor
        delete m_ptr;
    }

    /* operator overload */
    Callable& operator=(const Callable& other) { // copy assignment
        if (&other == this) return *this;
        
        delete m_ptr;
        if (other.m_ptr) {
            m_ptr = other.m_ptr;
        }
        return *this;
    }
    
    /* method */
    void call() {
        m_ptr->call();
    }

private:
    Base* m_ptr = nullptr;
};

