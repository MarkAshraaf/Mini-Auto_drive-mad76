classdef OptimAStar4 < handle

    properties (Access = public)
        grid
        % complete list
        % "Constant" suggested by Matlab

    end
    
    properties (Constant, Access = private)
        pointsMax = 300;
        % max. points number of planned path
        rmin = 0.4;
        % min turning radius
        pathInterpolation = 0.02;
%         fieldNameHead = "k";
        %  in struct the field name must start with character
        scaleKappa = 1e-3;
    end
    
    properties (Access = public)
%         set = containers.Map('KeyType', 'uint32', 'ValueType', 'any');
%         set
        container;
%         containerLen = 0;
        % set in construtor einpacken
%         openHeap = nav.algs.internal.PriorityQueue(5);
        openHeap;
        OptimalID = 0 % in double
        pathFound = false;
        pathMatrix = zeros(300,2);
        pathPoints_rubins = 0;
        
        % priority queue for open list
        % 5 elements: HashID, parentID, F, G, H
        % attention: in Priority Queue Type of ID is double

            
    end
    
    methods (Access = public)
%         function obj = OptimAStar4(grid,setKeyType, setValueType)
%             obj.grid = grid; % object grid
%             obj.set = containers.Map('KeyType', setKeyType, 'ValueType', setValueType);
% 
%         end
        
        function obj = OptimAStar4(grid, paramPriority,sizeContainer)
            obj.grid = grid; % object grid
            obj.openHeap = nav.algs.internal.PriorityQueue(paramPriority);
            obj.container = struct(...
                'IDs', zeros(1,sizeContainer),...
                'isClosed', zeros(1,sizeContainer),...
                's1', zeros(1,sizeContainer),...
                's2', zeros(1,sizeContainer),...
                'psi', zeros(1,sizeContainer),...
                'sumDist', zeros(1,sizeContainer),...
                'sumKappa', zeros(1,sizeContainer),...
                'hValue', zeros(1,sizeContainer),...
                'parentID', zeros(1,sizeContainer));
            
%             obj.set = containers.Map('KeyType', setKeyType, 'ValueType', setValueType);

        end
    end
    
    methods (Access = public)         
        function isPath = plan(obj)
            % modified, struct as container for open and close set
            obj.pathFound = false;
%             % clear set an openHeap
%             keysSet = obj.set.keys;
%             obj.set.remove(keysSet);
            % initiate the container, 
            % not necessary? every instantiate includes already the pre-allocation
%             obj.container.IDs = zeros(1,obj.containerLen);
%             obj.container.isClosed = zeros(1,obj.containerLen);
%             obj.container.s1 = zeros(1,obj.containerLen);
%             obj.container.s2 = zeros(1,obj.containerLen);
%             obj.container.psi = zeros(1,obj.containerLen);
%             obj.container.sumDist = zeros(1,obj.containerLen);
%             obj.container.sumKappa = zeros(1,obj.containerLen);
%             obj.container.hValue = zeros(1,obj.containerLen);
%             obj.container.parentID = zeros(1,obj.containerLen);
            if (~obj.openHeap.isEmpty())
                while (~obj.openHeap.isEmpty())
                obj.openHeap.pop()
                end
            end                      
            % set goal
            obj.grid.getGoalGrid();            
            % enqueue start node
            nodeStart = OptimNode2(obj.grid, obj.grid.sStart, obj.grid.keyStart.psi);
            hashStart = obj.grid.keyStart.hash();
            % get the field name for the container
            % type field name: string
%             IDstart = obj.getIDstruct(hashStart);
            % push start node in openHeap and complete set
            getH = nodeStart.getAStarH();
            obj.container.IDs(1)= double(hashStart);
%             obj.container.nodes(1) = nodeStart;
            obj.container.isClosed(1) = 0;
            obj.container.s1(1) = obj.grid.sStart(1);
            obj.container.s2(1) = obj.grid.sStart(2);
            obj.container.psi(1) = obj.grid.keyStart.psi;
            obj.container.sumDist(1) = 0;
            obj.container.sumKappa(1) = 0;
            obj.container.hValue(1) = getH;
            obj.container.parentID(1) = 0;
            
            obj.openHeap.push([double(hashStart), eps, 0+getH, 0, 0]);
            % instead 0 with eps, positiv value needed in Matlab 2021
         
            
            % iterate
            % main loop

             while ((~obj.openHeap.isEmpty())&&(obj.pathFound == false))
                 % get the node with min_f fron priority queue
                 IDCur = obj.openHeap.top(); % 1x5 Matrix, get the node
                 IDCur = uint32(IDCur(1)); % get the node ID
                 [~,idx] = ismember(double(IDCur),obj.container.IDs);
                 % build the node
                 nodeCur = OptimNode2(obj.grid, [obj.container.s1(idx);obj.container.s2(idx)],...
                     obj.container.psi(idx));
                 nodeCur.sumDist = obj.container.sumDist(idx);
                 nodeCur.sumKappa = obj.container.sumKappa(idx);
                 % not right, sumDist und sumKappa not assigned
%                  nodeCur = obj.container.nodes(idx); % get the node from container
                 % move the node from open set to close set
                 obj.openHeap.pop();
                 % obj.set.remove(IDCur); % is necessary?
%                  nodeCur.isClosed = true;
                 % push in modified node in container
                 obj.container.isClosed(idx) = 1;
                 % 20211115 whether save in container necessary?
                 % check if goal has been reached
                 if (nodeCur.isGoalReached())
                     % store the current key as optimal
                     obj.OptimalID = double(IDCur);
                     obj.pathFound = true;
                 else
                     % update neighbors, call the internal function
%                      obj.expandNode(IDCur);                     
%                      obj.expandNode3(IDCur,nodeCur);
                         % if dubins curve from current node to goal
                         % exists and collision free, then path found, else
                         % expand the node
                     if (~obj.isDubinsCollision(nodeCur))
                         obj.pathFound = true;
                         obj.OptimalID = double(IDCur);
                         %  save current node key and trace back, and then
                         %  bond with the found Rubins-kurve
                         break;
                     else
                         obj.expandNode7(IDCur,nodeCur);
                     end

                                        
                 end
%                  obj.showSet();
             end
             isPath = obj.pathFound;
            
                                                
        end
        
        function f = isDubinsCollision(obj, node)
            f = false;
%             dubConnObj = dubinsConnection;
            goalPsi = mod(atan2(obj.grid.nrl(2),obj.grid.nrl(1))-pi,2*pi);
            % original vector "nrl" opposite to driving direction
            % range[0,2*pi]
%             if (goalPsi>pi)
%                 goalPsi = goalPsi - 2*pi;
%             end
            startPose = [node.s(1) node.s(2) node.key.psi];
            goalPose = [obj.grid.scGoal(1) obj.grid.scGoal(2) goalPsi];
            pathMat = dubins_curve(startPose, goalPose,OptimAStar4.rmin,...
                OptimAStar4.pathInterpolation,true);
            % get the path matrix
            % open source function dubins_curve
            % (start, goal, min turning radius, interpolation length, plot when "true")
            % start goal vector in [s1, s2, psi]
            pathLen = size(pathMat,1);
            % get the row number
            for ii = 1: pathLen
                s1raw = uint16(pathMat(ii,1)/3*150);
                s2raw = uint16(pathMat(ii,2)/2*100);
                if (obj.grid.occuGrid(100-s2raw+1,s1raw))
                    f = true;
                    break;
                end                           
            end
            if (f==false)
                obj.pathMatrix(1:pathLen,1:2) = pathMat(:,1:2); % delete the third row
%                 obj.pathMatrix(1:pathLen,2) = pathMat(:,2);
                obj.pathPoints_rubins = pathLen;
            end                       
            
            
        end
        
%         function f = isDubinsCollision_original(obj, node)
%             f = false;
%             dubConnObj = dubinsConnection;
%             goalPsi = mod(atan2(obj.grid.nrl(2),obj.grid.nrl(1))-pi,2*pi);
%             % original vector "nrl" opposite to driving direction
%             if (goalPsi>pi)
%                 goalPsi = goalPsi - 2*pi;
%             end
%             startPose = [node.s(1) node.s(2) node.key.psi];
%             goalPose = [obj.grid.scGoal(1) obj.grid.scGoal(2) goalPsi];
%             dubConnObj.MinTurningRadius = OptimAStar4.rmin;  
%             [pathSegObj, ~] = connect(dubConnObj,startPose,goalPose);
%             len = pathSegObj{1}.Length;
%             pathMat=interpolate(pathSegObj{1},0:0.02:len);
%             pathLen = size(pathMat,1);
%             % get the row number
%             for ii = 1: pathLen
%                 s1raw = uint16(pathMat(ii,1)/3*150);
%                 s2raw = uint16(pathMat(ii,2)/2*100);
%                 if (obj.grid.occuGrid(100-s2raw+1,s1raw))
%                     f = true;
%                     break;
%                 end
% %                     success = ~(obj.grid.occuGrid(OptimNode2.s2qMax-nextNode.key.sRaw(2)+1,...
% %                     nextNode.key.sRaw(1)))                              
%             end
%             if (f==false)
%                 obj.pathMatrix(1:pathLen,1:2) = pathMat(:,1:2); % delete the third row
% %                 obj.pathMatrix(1:pathLen,2) = pathMat(:,2);
%                 obj.pathPoints_rubins = pathLen;
%             end
%             
% %             f = false;                       
%             
%             
%         end
        
        function [npoints, matrixPath] = getPath5(obj)
            % rework for struct as container
            % trace back
%             if obj.pathFound == true
                pathMat = zeros(OptimAStar4.pointsMax,2);
                ID = obj.OptimalID;
                IDstart = double(obj.grid.keyStart.hash);
                 in = 1;
                 while (ID~= IDstart)
                     % get the target Node from complete set
                     % get the fieldname of OptimalKey
%                      IDstruct = obj.getIDstruct(key.hash());
                     [~, idx] = ismember(ID,obj.container.IDs);
                     nodeS1 = obj.container.s1(idx);
                     nodeS2 = obj.container.s2(idx);
%                      node = obj.container.nodes(idx);
                     pathMat(in,:) = [nodeS1 nodeS2];
                     % reset the key and counter
                     ID = obj.container.parentID(idx);
                     in= in+1;                                                                  
                 end
                 % push the start node
                 [~, idx] = ismember(IDstart,obj.container.IDs);
                 nodeS1 = obj.container.s1(idx);
                 nodeS2 = obj.container.s2(idx);
                 pathMat(in,:) = [nodeS1 nodeS2];
                 % first node as empty, because 
                 % pathPoints = i -1
                 % cut the matrix
                 pathMat(in+1:OptimAStar4.pointsMax,:) = [];
                 % flip the matrix
                 pathMat = flip(pathMat,1);
                 %  shift the Rubins-matrix by (i-2) to bond, last one of
                 %  rubins matrix and the beginning of pathMat the same
                 obj.pathMatrix = circshift(obj.pathMatrix,in-1,1);
                 obj.pathMatrix(1:in-1,1:2) = pathMat(1:in-1,1:2);
                 npoints = in-1+obj.pathPoints_rubins;
                 matrixPath = obj.pathMatrix;
%                  pathMatrix = obj.pathMatrix;
%             end
%             npoints = obj.pathPoints;
%             pathMatrix = obj.pathMatrix;
        end  
        
         

         function f = expandNode7(obj,curID,curNode)
            % rework the code for struct as container
            % type key: OptimNode2Key
            % get current node
%             curNode = obj.set(nodeID);
            % severe bug before, the node should be read from the container
            %, not newly hashed
            
            % get dpsiList
            dpsiList = curNode.getdpsiList();
            for i = 1:length(dpsiList)
%             for i = 1:17
                [valid, nextNode, successorID] = curNode.integrateForward(dpsiList(i));
              if (valid)                    
                    % successorID type unit32
%                     successorID = nextNode.key().hash(); 
                    % check nextNode whether in open or close list
                    % get the field name for struct
%                     IDstruct = obj.getIDstruct(successorID);
                    [~,idx] = ismember(double(successorID), obj.container.IDs);
                    if (idx~=0)
                        % oldNode: owns the same ID with successor
%                         oldNode = obj.container.nodes(idx);
                        % get OptimNode2 with the field name
                        % nextNode in openlist not in close list
                        if (obj.container.isClosed(idx)~=1)
                            newG = nextNode.getAStarG();
                            % search G of old node 
                            oldG = obj.container.sumDist(idx)+...
                                OptimAStar4.scaleKappa*obj.container.sumKappa(idx);
                                if (newG < oldG)
                                % update oldNode in heap
%                                 oldNode.s = nextNode.s;
%                                 oldNode.sumDist = nextNode.sumDist;
%                                 oldNode.sumKappa = nextNode.sumKappa;
%                                 oldNode.prevKey = nextNode.prevKey;
                                % push updated oldNode in heap
%                                 obj.container.nodes(idx) = nextNode;
                                    newH = nextNode.getAStarH();
                                    obj.container.s1(idx) = nextNode.s(1);
                                    obj.container.s2(idx) = nextNode.s(2);
                                    obj.container.psi(idx) = nextNode.key.psi;
                                    obj.container.sumDist(idx) = nextNode.sumDist;
                                    obj.container.sumKappa(idx) = nextNode.sumKappa;
                                    obj.container.hValue(idx) = newH;
                                    obj.container.parentID(idx) = double(curID);
                                    
%                                 % first update node then f value in
%                                 % priotity queue because of the function
%                                 % getAStarF
                                % update oldNode with new f and parentID
                                    obj.openHeap.push([double(successorID), double(curID),...
                                    newH()+newG, 0, 0]);
                                end
                        else
                            continue;
                            % in close list, jump to next loop
                        end
                    else
                        % successor neither in close nor in open
                        % add successor to openlist:
                        % not any more append the node in struct
                        % insert the node array at first line with ID = 0
                        nextG = nextNode.getAStarG();
                        nextH = nextNode.getAStarH();
                        
                        [~,loc0]= ismember(0, obj.container.IDs);
                        obj.container.IDs(loc0) = double(successorID);
%                         obj.container.nodes(idx) = nextNode;
                        obj.container.isClosed(loc0) = 0;
                        obj.container.s1(loc0) = nextNode.s(1);
                        obj.container.s2(loc0) = nextNode.s(2);
                        obj.container.psi(loc0) = nextNode.key.psi;
                        obj.container.sumDist(loc0) = nextNode.sumDist;
                        obj.container.sumKappa(loc0) = nextNode.sumKappa;
                        obj.container.hValue(loc0) = nextH;
                        obj.container.parentID(loc0) = double(curID);
                        obj.openHeap.push([double(successorID), double(curID),  ...
                            nextG+nextH, 0, 0])
                    end
              end
            f = true;            
            end
         end
         
         
         
         
    end
    
    
end