#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class TaskManager {
	vector<string> tasks;
public:
	
	void AddTask(string task) {
		tasks.push_back(task);
	}

	void DeleteTask(string task) {
		tasks.erase(remove(tasks.begin(), tasks.end(), task), tasks.end());
	}

	void ShowTasks() {
		cout << "Tasks: " << endl;
		for (int i = 0; i < tasks.size(); i++) {
			cout << i + 1 << ". " << tasks[i] << endl;
		}
	}

};

class Command {
public:
	virtual void Execute() = 0;
	virtual void Undo() = 0;
	virtual ~Command() = default;

};

class AddTaskCom :public Command {
private:
	TaskManager* manager;
	string task;

public:
	AddTaskCom(TaskManager* obj, const string& task)
	{
		manager = obj;
		this->task = task;
	}
	void Execute()override {
		manager->AddTask(task);
	}
	void Undo()override {
		manager->DeleteTask(task);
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

	}
	void Undo() override {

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
			lastCom->Execute();
			redoStack.pop();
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
}
