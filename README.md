# Preamble

This project is the exam admission pre-requisite for the course Transaction Processing at the XXXXXXXXX
Magdeburg.
In this project you will implement a parallel transaction manager for single-node transaction management on a single
node and subsequently extend your implementaion that guarantees distributed transaction processing with conflict
serialiability.
The project is planned to be easily solvable by a team of 2-3 students, but you can also implement the system alone if
you want.

For development of your own transaction mechanisms, _we highly recommend that you extend existing classes using
inheritance and composition instead of rewriting existing classes in order to gain a clean and easily understandable
implementation_. To run your own implementation instead of the example scheduler, make sure to replace classes used in
`main.cpp` lines 22-25 with your own implementations.

In the following, we will give a quick rundown how to setup the project on your machine and where to find starting
points for your own implementation.

# Requirements

It is likely that the project runs properly only under Linux, hence we only support Linux for development. If you do not
have a Linux system, you can still try to get the project working on your machine. Alternatively, feel free to use the
Docker setup. Other dependencies you might need depending on the setup is either:

- java >= 16
- graphviz
- gnuplot
- CMake >= 3.16
- C++ compiler GCC, Clang, etc.
- clojure & leiningen for testing (https://leiningen.org/#install)

OR

- Docker

# Setup

You are free to choose the setup of your liking. You can also do development on the docker container on Linux. In any
case, make sure
your changes are persisted outside the container!

## Development non-Docker

1. Install requirements
2. Set up the project using cmake `cmake --preset dev` (alternatively use an IDE of your choice)
3. Build the project with `cmake --build --preset dev`.
4. Run the tests for example by using `cd build/dev && ctest .`. The single node serializability should pass, the
   distributed test should fail.
5. Make yourself familiar with the project. A serial scheduler with a naive key-value store is implemented for your
   reference. You will implement a parallel scheduler and probably have to adjust the key-value store as well.
6. There are multiple CMake presets available for various purposes. The `dev` profile can be considered default, it
   enables warnings and debug symbols for simple and fast debugging. The `release` preset configures an optimized build
   which will finally be used to test your implementation.
   The `debug` profile enables sanitizers to detect memory leaks and undefined behavior in addition to debug symbols.
   The `debug-tsan` preset can be used to debug race conditions due to parallel execution. Since the thread sanitizer
   cannot be used together with address sanitation, memory leaks are not detected.
7. If you add modules that should be compiled, please add them to the respective obj-library in the CMakeLists.txt of
   the module.

## Docker

Build the development container: `docker build -t tx-dev .`.

Start the container: `docker run -it --rm -v .:/workspace tx-dev`.
You will be logged into a running shell session of the container. Once there proceed with Development setup from step 2.
Once done, you
can connect your IDE and use the dockerr container as dev container or work directly in the container.

# Project Overview

The project has the form of a typical project. The `tests` directory contains a set of "throw-away" unit tests for
testing the networking component of the project.

The `lib` directory contains all code separated in `include` containing all headers and `src` containing source files.
The system is composed of three main components: `storage`, `system` and `transactions` and the corresponding
directories contain related code.

Some components have a separate `impl` directory to provide implementation of interfaces or classes. If you want a
custom implementation of those interfaces, please put your code there as well.

The `system` component contains background classes and utilities you might want to use (e.g. Logger or JSONMessage) but
also classes for the framework to function. You should not need to change any code here.

The `storage` component contains the implementation of your storage structure to store the database. The default
implementation is a key-value store just build upon an `unordered_map`. You might want to implement your own storage
strucuture by inheriting from `KVStore`.

The `transactions` component contains functionality that is either for communication of transaction workloads between
nodes or for local transaction management and execution.

The `build` directory will be created upon configuration of CMake. It will contain configuration, dependencies and build
artifacts in subdirectories corresponding to the chosen CMake profile.

The `cmake` directory contains some helper functions to enable and configure warnings, sanitizers and the linter.
The project makes heavy use of CMake and Boost, so feel free to use further features of boost if you want. If you have
to add additional structuring to the project, you will have to adjust the CMake structure.

Please refrain to use libraries that will provide you with transaction management components such as timestamp ordering
libraries or transaction protocol libraries, amongst others.
If you want to use a library not provided, feel free to reach out.

In the following, we will briefly lay out the existing functionality in the components that you might have to adapt or
extend.

## Storage

Storage-related functionality in the framework is controlled by the `KVStore` interface. Every concrete storage
structure you implement to store the transactions results should inherit from this class and implement its methods.
This way, you can simply replace any storage backend. In addition, if you implement a custom `KVStore`, the
implementation should reside in the impl subdirectory.
For an example implementation of KVStore, you can take a look at the `NaiveKVStore` class, which implements `KVStore`
and stores the data using a simple hash map.
This is suffient for a serial scheduler where you cannot have race-conditions by multiple threads accessing the store in
parallel. For your setup however you will likely adapt the store or reimplement it entirely.

## Transaction Processing

The transaction processing is largely handled as presented in the lecture. The central component for managing the
transactions and their execution is the `TransactionManager`.
The the class provides an interface that will be called if new transactions arrive. In addition, the transaction manager
will handle distributed transaction coordination via the `TransactionServer`.
The transaction manager also holds the storage that it uses on transaction execution. You will implement your own
transaction manager by inheriting from the `TransactionManger` class and override its pure virtual mathods.
For reference on how the methods can be implemented, you can have a look at the `SerialScheduler` class that implements
a serial scheduler executing transactions in a serial, such trivially serializable, fashion.
The `execute_transaction` method of the `TransactionManager` class is responsible for the actual execution of the
transaction. The transaction is passed as a sequence of read and write operations (`ReadOp`, `WriteOp`).
Transactions are executed using the visitor pattern, visiting one operation after another and executing the operation on
the store. An example visitor executing the reads and writes can be found in the class `NativeOpExecutor`. If you want
to impleemnt your own executor, you can inherit from the `OperationExecutor` interface.

## Networking

![Networking Example](./networking.svg)

While no component on its own, networking is still relevant for the communication between the serializability tester as
well as between nodes to process transaction correctly.
The serializability tester will directly feed transactions to a transaction manager via its `execute_transaction` method
as a local client, so no explicit messaging is required.
For a distributed setup, message exchange between nodes is needed, as the serialiability tester will always use
`execute_transaction` but as a client on any node and the nodes then have to execute the transaction together.
The low-level networking stack uses Boost asio and is abstracted in different points in the system and transaction
processing components,
mostly in the `Peer` and `TransactionServer` classes.
If you wish, you can still extend functionality by extending the classes, though, normally just using their `send` and
`receive` functionality should be more than sufficient for communication of your nodes. Nodes are subsequently numbered
from [0-n].
The node number will be sent on initialization by the serializability tester. Upon init, the `TransactionServer` will
also establish incoming and outgoing connections to all peers.
Functionality beyond session management and sending and receiving messages is up to your implementation.
Messages are always send synchronously, while receiving a message works through a future that gets ready as soon as a
message is received.
Messages are in a JSON format, the content of the message sent is up to you, as you are responsible for accessing the
JSONMessage body which is a `boost::json::object`.

## Serialiability Testing

For serializability testing, we rely on the maelstrom framework, a framework for testing of consistency guarantees in
distributed systems.
The framework is written in clojure and uses Elle as serializability checker. Maelstom can only identify that a system
has serialiability issues, it cannot prove its absense.
Therefore, it is a good idea to run the tests multiple times, even though the usual anomalies should appear rather
quickly. Furthermore, since serialiability testing is NP-complete, the analysis phase grows fast in time and memory
consumption with a longer test time.
Maelstrom works by starting a system with a predefined number of nodes and sending messages via stdin to those nodes. In
this task, the messages are txn-list-append messages. This message type allows maelstrom to test for a bunch of
anomalies.
The messages send are transactions containing a sequence of read and append operations. Read operations read the list
value behind a key and append operations add an element to a list of values.

``` json
{"src": "c0", "dest": "n0", "body": {"txn":[["append",9,1],["r",9,null],["append",8,1],["append",9,2]],"type":"txn","msg_id":1}}
```

The nodes have to return via stdout the operation results as follows:

``` json
{"src": "c0", "dest": "n0", "body": {"txn":[["append",9,1],["r",9,1],["append",8,1],["append",9,2]],"type":"txn","msg_id":1}}
```

The messages are automatically parsed and transformed to JSON, you don't have to implement anything at this end. It is
already taken care of if you implement the TransactionManager interface.
For more information take a look at the maelstrom documentation or code in the `system` component.

# Passing Criteria

You pass the task if:

- You submit your solution to the eLearning in time
- Your system compiles and runs on a Linux machine with Ubuntu 26.04
- Your implementation is a concurrent scheduler using scheduling methods we discussed in the lecture or beyond on
  individual approval (e.g. if you found an interesting approach in a paper that you want to try out)
- Your transaction system passes a 10-minute test with a saturating number of transactions (depending on the machine and
  the performance of your implementation) while holding the serializability property for your system.
- You implemented the system yourself without relying on libraries that directly aided in fulfilling any properties of
  your system (e.g. APIs implementing Raft or other schedulers). Additional dependencies have to be approved
  individually!


# Submission

One of your team members have to submit the archived project sources (.zip, etc.) in the eLearning task submission
before the deadline together with a short description stating which transaction processing mechanisms you implemented.
Late submissions are not accepted. You can use the command `make package_source` in the build directory to generate a
zip containing all project files for submission.
Please double-check the archive you upload for completeness.
