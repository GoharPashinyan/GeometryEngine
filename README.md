Project name - GeometryEngine

This is a CAD project where you can create multiple planes. On each plane you can create geometric objects "circles, points, and lines".
The project written in C++. It uses a Node.js client to communicate with the C++ server.

The first step you can create Plane. If there is no active plane you cannot create any geometric object.


                        -----------Plane-----------

To create a Plane you need provide parameters:
        Action      - action type (PlaneAction) send 0 means Plane
        Operation   - 0 means create plane
        Point       - center point of the plane
        X direction - direction of the X-axis
        Y direction - direction of the Y-axis
        Z direction - direction of the Z-axis
        Length      - length of the plane.

To update a Plane you need provide parameters:
        Action      - action type (PlaneAction) send 0 means Plane
        Operation   - id(exampe 10) which plane to update
        Point       - center point of the plane
        X direction - direction of the X-axis
        Y direction - direction of the Y-axis
        Z direction - direction of the Z-axis
        Length      - length of the plane.

To activate a plane, you  only need 3 parameters:
        Action      - action type (PlaneAction) send 0 means Plane
        Operation   - id plane,  of which plane to activate
        Operation   - -2 means activate plane

To deactivate a plane, you only need 3 parameter:
        Action      - action type (PlaneAction) send 0 means Plane
        Operation   - id plane,  of which plane to activate
        Operation   - -3 means deactivate plane 

-Constraints
        - Your plane have only 6 direction, (direction coordinats correct when X x Y == Z)
                X = (1, 0, 0)   Y = (0, 1, 0)    Z = (0, 0, 1)
                X = (1, 0, 0)   Y = (0, -1, 0)   Z = (0, 0, -1)
                X = (1, 0, 0)   Y = (0, 0, -1)   Z = (0, 1, 0)
                X = (1, 0, 0)   Y = (0, 0, 1)    Z = (0, -1, 0)
                X = (0, 1, 0)   Y = (0, 0, 1)    Z = (1, 0, 0)
                X = (0, 1, 0)   Y = (0, 0, -1)   Z = (-1, 0, 0)
        - Length must be a positive number (int or double value)
        - Length miimum size is 10
        - Length maximum size is 2000
        - Center point must lie on the coordinate plane(XY->Z = 0, XZ->Y = 0, YZ->X = 0)
        - Only one plane can be active.You cannot create another plane if have active Plane
        - If the Plane is udpated, all components on it are updated. // Posiible to not implement

-Plane management
        - Create Plane
        - Update Plane //not implement
        - Activate Plane
        - Deactivate Plane

-Example
        1. Create Plane: Send a JSON array with the following parameters: [0, 0, [0, 0, 0], [1, 0, 0], [0, 1, 0], [0, 0, 1], 10]
           Answer: Return created coordinates: ID Position, xDirecton, yDirection, zDirection and Length.
        {
                "id": 1,
                "plane": {
                        "center": [0, 0, 0],
                        "length": 10,
                        "x": [1, 0, 0],
                        "y": [0, 1, 0],
                        "z": [0, 0, 1]
                },
                "status": "Plane created"
        }
        2. Update Plane: Send a JSON array with the following parameters: [0, id, [0, 0, 0], [1, 0, 0], [0, -1, 0], [0, 0, -1], 20]
           Answer: Return update coordinates: ID Position, xDirecton, yDirection, zDirection and Length.
        {
                "id": 1,
                "plane": {
                        "center": [0, 0, 0],
                        "length": 20,
                        "x": [1, 0, 0],
                        "y": [0, 1, 0],
                        "z": [0, 0, 1]
                },
                "status": "Plane created"
        }
        3. Activate Plane: Send a JSON array with the following parameters: [0, id, -2]
           Answer: Return id which plane activate: Return the Id and that object what have in Plane.
        {
                "id": 2
                "objects id"
                        "circle": 5, 6
                        "line": 3, 4
                        "point": 7, 8, 9
                "status": "Plane activate"
        }
        4. Deactivate Plane: Send a JSON array with the following parameters: [0, id, -3]
           Answer: Return the Id which plane deactivate:
        {
                "id": 2
                "status": "Plane deactivate"
        }

                        -----------Line-----------

If you have an active plane you can create a Line.

To create a Line you need to provide parameters:
        Action      - action type (LineAction), 1 means Line
        Operation   - 0 means create line
        Point1      - starting point of the line
        Point2      - endpoint of the line

To update a Line you need to provide parameters:
        Action      - action type (LineAction), 1 means Line
        Operation   - id(exampe 10) which line to update
        Point1      - starting point of the line
        Point2      - endpoint of the line

-Constraints
        - p1 and p2 cannot be one coordinate
        - if not active plane we cannot create Line
        - you must make sure that p1 and p2 in the plane, otherwise the program will throw an error message

-Line management
        -Create line
        -Update line

-Example 
        1. Create Line: Send JSON format array provide parameters: [1, 0, [1, 0, 0], [0, 1, 0]]
           Answer: Return created coordinates: ID Point1 and Point2:
        {
        "id": 2,
        "line": {
                "p1": [1, 0, 0],
                "p2": [0, 1, 0]
                },
        "status": "Line created"
        }
        2. Update Line: Send JSON format array provide parameters: [1, id, [1, 2, 0], [4, 1, 0]]
           Answer: Return update coordinates: ID Point1 and Point2:
        {
        "id": 2,
        "line": {
                "p1": [1, 2, 0],
                "p2": [4, 1, 0]
                },
        "status": "Line updated"
        }


                        ----------Circle------------

If you have an active plane you can create a Circle.

To create a Cirle you need to provide parameters:
        Action      - action type (CircleAction), 3 means Circle
        Operation   - 0 means create circle
        Point       - center coordinate
        double      - radius coordinate

To update a Circle you need to provide parameters:
        Action      - action type (CircleAction), 3 means Circle
        Operation   - id(exampe 10) which circle to update
        Point       - center coordinate
        double      - radius coordinate
        Point       - normal vector coordinate

-Constraints
        - circle has a bounding box, and it must be ensured that the circle lies in the plane , otherwise the program will throw an error message
        - if not active plane we cannot create Circle
        - circle have a normal vector, this shows whether the circle is on a plane or not.

-Circle management
        -Create Circle
        -Update circle

-Example 
        1. Create Circle: Send JSON format array provide parameters: [3, 0, [0, 3, 2], 3, [1, 0, 0]]
           Answer: Return created coordinates: ID center normal and radius:
        {
        "circle": {
                "center": [0, 3, 2],
                "normal": [1, 0, 0],
                "radius": 3
                },
        "id": 2,
        "status": "Circle created"
        }
        2. Update Circle: Send JSON format array provide parameters:[3, 2, [0, 5, 4], 4, [1, 0, 0]]
           Answer: Return update coordinates: ID, center and radius: 
           {
           "circle": {
                "center": [0, 5, 4],
                "normal": [1, 0, 0],
                "radius": 4
                },
           "id": 2,
           "status": "Circle updated"
           }


                        -----------Point------------

If you have an active plane you can create a Point.

To create a Point you need to provide the following parameters:
        Action      - action type (PointAction), 2 means Point
        Operation   - 0 means create Point
        X           - Point X coordinate, double type
        Y           - Point Y coordinate, double type
        Z           - Point Z coordinate, double type

To update a Point you need to provide the following parameters:
        Action      - action type (PointAction), 2 means Point
        Operation   - id means Point update
        X           - Point X coordinate, double type
        Y           - Point Y coordinate, double type
        Z           - Point Z coordinate, double type

-Constraints
        - If not active plane we cannot create Point
        - You must make sure that Point in the plane, otherwise the program will throw an error message

-Point management
        - Create Point
        - Update Point

-Example
        1. Create Point: Send JSON format array provide parameters: [2, 0, [0, 3, 4]]
           Answer: Return created coordinates: ID and Point: 
        {
        "id": 2,
        "point": {
                "point": [0, 3, 4]
                },
        "status": "Point created"
        }
        2. Update Point: Send JSON format array provide parameters: [2, 2, [0, 5, 4]]
           Answer: Return update coordinates: ID and Point: 
        {
        "id": 2,
        "point": {
                "point": [0, 5, 4]
                },
        "status": "Point updated"
        }


                        ----------Delete--------------
To delete an object, you must specify the following parameters: [4, [1, 2]]
        Operation - 4 means Delete objects
        Array     - give an array that represents the addresses of the objects that need to be deleted

-Constraints
        - Cannot delete the active Plane
        - Cannot delete both a plane and other non-plane objects at the same time.
        - Cannot delete objects from an inactive plane

-Example
        1. Delete point line and circle from active plane: [4, [6, 7, 8]]
           Answer:
           {
                "ids": [6, 7, 8],
                "status": "Objects deleted"
           }
        2. Delete multiple inactive planes: [4, [1, 5]]
           Answer:
           {
                "ids": [1, 5],
                "status": "Objects deleted"
           }



--------------------------------Program Structure---------------------------
-client 
-------src()
-------integration_tests()
-include
-------exception() 
-------geometry()
---------------action()
---------------engine()
---------------kernel()
---------------safe_object.h
-------parser()
-server()
-------main.cpp
-------webSocketServer.cpp
-------webSocketServer.h
-src
-------exception()
-------geometry()
---------------action()
---------------engine()
---------------kernel()
---------------safe_object.cpp
-------parser()
-unit_test()

-integration_tests()  This file contains the tests for the entire program. There are various cases here that check whether the created geometric objects are created correctly or not.

-exception()  The GeometryException error code handler. Used when the user enters an invalid parameter. Also uses nlohmann::json::parse_error to catch json errors and std::exception& to catch C++ and hidden errors

-geometry()   Here is project basic Geometry program. Have divided it into 3 parts: kernel, engine, action. When worked in object  Kernel file write vector, point, line, circle and plane class. When we work with an object, the ACTION level determines which operation on the geometric object should be called. And within the ACTION, the action to be performed is determined, which is done at the ENGINE level, and the kernel level is used for each.

-webSocketServer  This is project C++ server and it provides the connection with the client. This is where TRY CATCH are made and in case of incorrect data, the appropriate message is sent back to the user.

-safe_object  This file is project storage. It stores all objects as we create them and allows us to work with those objects later.

-parser()     Parser helps parse a JSON file into objects so that our program can work with that data.

-unit_test()  unit test file



------------------------------Build and Run----------------------------

The program is built using CMAKE. You need a have 'ws' library.
Build command: Go to the /home/gohar/GeometryEngine folder
               Run the following commands in the terminal: cmake -S . -B build -DCMAKE_BUILD_TYPE=None
                                                           cmake --build build --clean-first -j$(nproc)
                We get build/GeometryServer.exe executable
                Run that exe command: ./build/GeometryServer
                On the client side we run the corresponding js file: node src/client.js

If want 
ASAN-build command: cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
                    cmake --build build-asan -j$(nproc)
                Run Unit Tests: ./build-asan/GeometryTests
                Run Integration Tests: ./build-asan/GeometryServer
                Open another terminal and run: cd client
                                               ./run_integration_tests.sh

Coverage-build command: Install gcovr:
                        cmake -S . -B build-coverage -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
                        cmake --build build-coverage -j$(nproc)
                        find build-coverage -name "*.gcda" -delete
                Run unit tests: ./build-coverage/GeometryTests
                Run integration test: ./build-coverage/GeometryServer
                        Open another terminal and run : ./run_integration_tests.sh
                Generate the coverage report from the project root directory: gcovr --root . --filter 'src/' --filter 'include/' --filter 'server/' build-coverage
