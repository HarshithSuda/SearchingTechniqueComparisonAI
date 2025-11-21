Graph Search Algorithm Visualizer 🕸️

A powerful, interactive tool to visualize and compare standard graph search algorithms (UCS, BFS, DFS, IDFS) in real-time. This project combines a high-performance C++ backend for algorithm execution with a modern HTML/JavaScript frontend (using Vis.js) to render beautiful, "net-like" network graphs.

🚀 Features

Multi-Algorithm Support: Visualize Uniform Cost Search, BFS, DFS, and Iterative Deepening DFS.

Interactive Graph: Drag, zoom, and pan nodes. Start (Green) and Goal (Red) are clearly marked.

Real-time Comparison: Instantly switch between algorithms to see path differences.

Smart Backend: Uses C++ for logic and JSON for efficient data transfer.

📸 Visualizations

See the algorithms in action:

Uniform Cost Search (UCS)
![UCS Result](Images/UCS.png)
Breadth-First Search (BFS)
![BFS Result](Images/BFS.png)
Depth-First Search (DFS)
![DFS Result](Images/DFS.png)
Iterative Deepening (IDFS)
![IDFS Result](Images/IDFS.png)




📊 Comparison Analysis

Below is my custom comparison table analyzing the performance (Time, Edges, Cost) of each algorithm based on the generated graph data.
![TABLE](Images/TableComparison.png)

🛠️ Tech Stack

Backend: C++ (Standard Template Library)

Frontend: HTML5, CSS3, JavaScript

Library: Vis.js Network for visualization

Data: nlohmann/json for serialization

⚙️ Quick Setup

Compile: g++ search_algos.cpp -o search_algos

Run: ./search_algos (Generates graph_data.js)

Visualize: Open index.html in your web browser.

🔮 Future Improvements

Add A* Search with heuristics.

Allow users to customize Start/Goal nodes from the UI.

Add animation delay to watch the "search frontier" expand step-by-step.

Author

Harshith Suda
Connect with me on [GitHub](https://github.com/HarshithSuda) & [LinkedIn](https://www.linkedin.com/in/harshith-suda-826155351/)
