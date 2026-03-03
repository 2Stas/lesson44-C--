#include <iostream>
#include <vector>
#include <stack>
#include <random>

using namespace std;



class Task {

	int id;
	string name;
	string satus;
	string priority;

	int generateId() {
		static random_device randID;
		static mt19937 generator(randID());
		static uniform_int_distribution<int> diap(1000, 9999);
		return diap(generator);
	}
public:
	Task(const string& name, const string& status = "Default", const string& priority = "Normal") {
		this->id = generateId();
		this->name = name;
		this->satus = status;
		this->priority = priority;
	}

	

	int getId() const {
		return id;
	}
	string getName() const {
		return name;
	}
	string getStatus() const {
		return satus;
	}
	string getPriority() const {
		return priority;
	}



	void SetName(const string& name) {
		this->name = name;
	}
	void SetStatus(const string& status) {
		this->satus = status;
	}
	void SetPriority(const string& priority) {
		this->priority = priority;
	}


};


class TaskManager {
	vector<Task> tasks;
public:
	
	void AddTask(const Task& task) {
		tasks.push_back(task);
	}

	void DeleteTask(const string& task) {
		for (auto iterator = tasks.begin(); iterator != tasks.end(); iterator++)
		{
			if (iterator->getName() == task) {
				tasks.erase(iterator);
				break;
			}
		}


	}

	void ShowTasks() {
		cout << "Tasks: " << endl;
		for (int i = 0; i < tasks.size(); i++) {
			cout << tasks[i].getId() << " " << tasks[i].getName() << " " << tasks[i].getStatus() << " " << tasks[i].getPriority() << endl;
		}
	}

};

class Command {
public:
	virtual void Execute() = 0;
	virtual void Undo() = 0;
	virtual void Redo() = 0;
	virtual ~Command() = default;

};

class AddTaskCom :public Command {
private:
	TaskManager* manager;
	Task task;

public:
	AddTaskCom(TaskManager* obj, Task& task)
	{
	
		manager = obj;
		this->task = task;
	
	}
	
	void Execute()override {
		manager->AddTask(task);
	}
	void Undo()override {
		manager->DeleteTask(task.getName());
	}
	void Redo()override {
		manager->AddTask(task);
	}


};

class RemoveTaskCom : public Command {
	TaskManager* manager;
	string task;
public:
	RemoveTaskCom(TaskManager* m, string& t)
	{
		manager = m;
		task = t;
	}
	void Execute() override {
		manager->DeleteTask(task);
	}
	void Undo() override {
		manager->AddTask(task);
	}
	void Redo() override {
		manager->DeleteTask(task);
	}

};

class UpdateTaskCom : public Command {
	TaskManager* manager;
	string oldTask;
	string newTask;
public:
	UpdateTaskCom(TaskManager* m, string& oldT, string& newT)
	{
		manager = m;
		oldTask = oldT;
		newTask = newT;
	}
	void Execute() override {
		manager->DeleteTask(oldTask);
		manager->AddTask(newTask);
	}
	void Undo() override {
		manager->DeleteTask(newTask);
		manager->AddTask(oldTask);
	}
	void Redo() override {
		manager->DeleteTask(oldTask);
		manager->AddTask(newTask);
	}
};

class ComManager {
	stack<shared_ptr<Command>> undoStack;
	stack<shared_ptr<Command>> redoStack;
public:
	void ExecuteCommand(shared_ptr<Command> com) {
		com->Execute();
		undoStack.push(com);
		while (!redoStack.empty()) {
			redoStack.pop();
		}
	}
	void Undo() {
		if (!undoStack.empty()) {
			auto lastCom = undoStack.top();
			undoStack.pop();
			lastCom->Undo();
			redoStack.push(lastCom);
		}
	}
	void Redo() {
		if (!redoStack.empty()) {
			auto lastCom = redoStack.top();
			
			redoStack.pop();
			lastCom->Execute();
			undoStack.push(lastCom);
		}
	}
};

int main()
{
	TaskManager space;
	ComManager comManager;
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, "Task1"));
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, "Task2"));
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, "Task3"));

	space.ShowTasks();

	comManager.Undo();

	space.ShowTasks();

	cout << "Redo: " << endl;
	comManager.Redo();
	space.ShowTasks();
}
