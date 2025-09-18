class StateBase {
  public:
  StateBase() = delete;

  virtual void onUpdate() = 0;
  virtual void onInit() = 0;
}

class StateManager {
  private:
  std::vector<std::unique_ptr<State>> states;
  unsigned activeState = 0;
  
  public:
  registerState(std::unique_ptr<State>> statePtr) {

  }
  
  void update() {
    
  }
}