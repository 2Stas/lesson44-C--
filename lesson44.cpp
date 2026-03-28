#include <iostream>
#include <vector>
#include <stack>
#include <random>

using namespace std;


class logger {
public:
	static void log(const string& msg) {
		cout << "LOG: " << msg << endl;
	}
};

class Task {

	int id;
	string name;
	string status;
	string priority;

	int generateId() {
		static random_device randID;
		static mt19937 generator(randID());
		static uniform_int_distribution<int> diap(1000, 9999);
		return diap(generator);
	}
public:
	Task(const string& name, const string& status = "New", const string& priority = "Normal") {
		this->id = generateId();
		this->name = name;
		this->status = status;
		this->priority = priority;
	}

	

	int getId() const {
		return id;
	}
	string getName() const {
		return name;
	}
	string getStatus() const {
		return status;
	}
	string getPriority() const {
		return priority;
	}

	void SetName(const string& name) {
		this->name = name;
	}
	void SetStatus(const string& status) {
		this->status = status;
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
		logger::log("Task added: " + task.getName());
	}

	Task DeleteTask(const string& task) {
		for (auto iterator = tasks.begin(); iterator != tasks.end(); iterator++)
		{
			if (iterator->getName() == task) {
				Task removed = *iterator;
				tasks.erase(iterator);
				logger::log("Task removed: " + removed.getName());
				return removed;
			}
		}



	}

	void ShowTasks() {
		cout << "Tasks: " << endl;
		for (int i = 0; i < tasks.size(); i++) {
			cout << tasks[i].getId() << " " << tasks[i].getName() << " " << tasks[i].getStatus() << " " << tasks[i].getPriority() << endl;
		}
	}

	void FilterByStatus(const string& status) {
		cout << "Tasks with status " << status << ": " << endl;
		for (const auto& task : tasks) {
			if (task.getStatus() == status) {
				cout << task.getId() << " " << task.getName() << " " << task.getStatus() << " " << task.getPriority() << endl;
			}
		}
	}

	void FilterByPriority(const string& priority) {
		cout << "Tasks with priority " << priority << ": " << endl;
		for (const auto& task : tasks) {
			if (task.getPriority() == priority) {
				cout << task.getId() << " " << task.getName() << " " << task.getStatus() << " " << task.getPriority() << endl;
			}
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
	AddTaskCom(TaskManager* obj, const Task& t)	: manager(obj), task(t) {}

	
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
	Task removedTask;
public:
	RemoveTaskCom(TaskManager* m, const string& name) : manager(m), task(name), removedTask("temp") {}
	void Execute() override {
		removedTask = manager->DeleteTask(task);
	}
	void Undo() override {
		manager->AddTask(removedTask);
	}
	void Redo() override {
		removedTask = manager->DeleteTask(task);
	}

};

class UpdateTaskCom : public Command {
	TaskManager* manager;
	string oldTask;
	string newTask;
public:
	UpdateTaskCom(TaskManager* m, string& oldT, string& newT) : manager(m), oldTask(oldT), newTask(newT) {}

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
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, Task("Task1",	"New", "High")));
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, Task("Task2", "Done", "Low")));
	comManager.ExecuteCommand(make_shared<AddTaskCom>(&space, Task("Task3", "InProgress", "Medium")));

	space.ShowTasks();

	space.FilterByPriority("High");
	space.FilterByStatus("Done");

	comManager.Undo();

	space.ShowTasks();

	cout << "Redo: " << endl;
	comManager.Redo();
	space.ShowTasks();
}
