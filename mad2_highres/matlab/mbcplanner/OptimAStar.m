classdef OptimAStar < handle

    properties (Access = public)
        grid
    end
    
    properties (Constant, Access = private)
        pointsMax = 300;
        rmin = 0.4;
        pathInterpolation = 0.02;
        scaleKappa = 1e-3;
    end
    
    properties (Access = public)
        container;
        openHeap;
        OptimalID = 0;
        pathFound = false;
        pathMatrix = zeros(300,2);
        pathPoints_rubins = 0;        
    end
    
    methods (Access = public)        
        function obj = OptimAStar(grid, paramPriority,sizeContainer)
            obj.grid = grid;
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
        end
    end
    
    methods (Access = public)         
        function isPath = plan(obj)
            obj.pathFound = false;
            if (~obj.openHeap.isEmpty())
                while (~obj.openHeap.isEmpty())
                obj.openHeap.pop()
                end
            end                      
            obj.grid.getGoalGrid();            
            nodeStart = OptimNode(obj.grid, obj.grid.sStart, obj.grid.keyStart.psi);
            hashStart = obj.grid.keyStart.hash();
            getH = nodeStart.getAStarH();
            obj.container.IDs(1)= double(hashStart);
            obj.container.isClosed(1) = 0;
            obj.container.s1(1) = obj.grid.sStart(1);
            obj.container.s2(1) = obj.grid.sStart(2);
            obj.container.psi(1) = obj.grid.keyStart.psi;
            obj.container.sumDist(1) = 0;
            obj.container.sumKappa(1) = 0;
            obj.container.hValue(1) = getH;
            obj.container.parentID(1) = 0;            
            obj.openHeap.push([double(hashStart), eps, 0+getH, 0, 0]);
            % main loop
             while ((~obj.openHeap.isEmpty())&&(obj.pathFound == false))
                 IDCur = obj.openHeap.top(); 
                 IDCur = uint32(IDCur(1));
                 [~,idx] = ismember(double(IDCur),obj.container.IDs);
                 nodeCur = OptimNode(obj.grid, [obj.container.s1(idx);obj.container.s2(idx)],...
                     obj.container.psi(idx));
                 nodeCur.sumDist = obj.container.sumDist(idx);
                 nodeCur.sumKappa = obj.container.sumKappa(idx);
                 obj.openHeap.pop();
                 obj.container.isClosed(idx) = 1;
                 if (nodeCur.isGoalReached())
                     obj.OptimalID = double(IDCur);
                     obj.pathFound = true;
                 else
                     if (~obj.isDubinsCollision(nodeCur))
                         obj.pathFound = true;
                         obj.OptimalID = double(IDCur);
                         break;
                     else
                         obj.expandNode(IDCur,nodeCur);
                     end

                                        
                 end
             end
             isPath = obj.pathFound;
            
                                                
        end
        
        function f = isDubinsCollision(obj, node)
            f = false;
            goalPsi = mod(atan2(obj.grid.nrl(2),obj.grid.nrl(1))-pi,2*pi);
            startPose = [node.s(1) node.s(2) node.key.psi];
            goalPose = [obj.grid.scGoal(1) obj.grid.scGoal(2) goalPsi];
            pathMat = dubins_curve(startPose, goalPose,OptimAStar.rmin,...
                OptimAStar.pathInterpolation,true);
            pathLen = size(pathMat,1);
            for ii = 1: pathLen
                s1raw = uint16(pathMat(ii,1)/3*150);
                s2raw = uint16(pathMat(ii,2)/2*100);
                if (obj.grid.occuGrid(100-s2raw+1,s1raw))
                    f = true;
                    break;
                end                           
            end
            if (f==false)
                obj.pathMatrix(1:pathLen,1:2) = pathMat(:,1:2);
                obj.pathPoints_rubins = pathLen;
            end                       
            
            
        end
        
        
        function [npoints, matrixPath] = getPath(obj)
                pathMat = zeros(OptimAStar.pointsMax,2);
                ID = obj.OptimalID;
                IDstart = double(obj.grid.keyStart.hash);
                 in = 1;
                 while (ID~= IDstart)
                     [~, idx] = ismember(ID,obj.container.IDs);
                     nodeS1 = obj.container.s1(idx);
                     nodeS2 = obj.container.s2(idx);
                     pathMat(in,:) = [nodeS1 nodeS2];
                     ID = obj.container.parentID(idx);
                     in= in+1;                                                                  
                 end
                 [~, idx] = ismember(IDstart,obj.container.IDs);
                 nodeS1 = obj.container.s1(idx);
                 nodeS2 = obj.container.s2(idx);
                 pathMat(in,:) = [nodeS1 nodeS2];
                 pathMat(in+1:OptimAStar.pointsMax,:) = [];
                 pathMat = flip(pathMat,1);
                 obj.pathMatrix = circshift(obj.pathMatrix,in-1,1);
                 obj.pathMatrix(1:in-1,1:2) = pathMat(1:in-1,1:2);
                 npoints = in-1+obj.pathPoints_rubins;
                 matrixPath = obj.pathMatrix;
        end  
        
         

         function f = expandNode(obj,curID,curNode)
            dpsiList = curNode.getdpsiList();
            for i = 1:length(dpsiList)
                [valid, nextNode, successorID] = curNode.integrateForward(dpsiList(i));
              if (valid)                    
                    [~,idx] = ismember(double(successorID), obj.container.IDs);
                    if (idx~=0)
                        if (obj.container.isClosed(idx)~=1)
                            newG = nextNode.getAStarG(); 
                            oldG = obj.container.sumDist(idx)+...
                                OptimAStar.scaleKappa*obj.container.sumKappa(idx);
                                if (newG < oldG)
                                    newH = nextNode.getAStarH();
                                    obj.container.s1(idx) = nextNode.s(1);
                                    obj.container.s2(idx) = nextNode.s(2);
                                    obj.container.psi(idx) = nextNode.key.psi;
                                    obj.container.sumDist(idx) = nextNode.sumDist;
                                    obj.container.sumKappa(idx) = nextNode.sumKappa;
                                    obj.container.hValue(idx) = newH;
                                    obj.container.parentID(idx) = double(curID);
                                    obj.openHeap.push([double(successorID), double(curID),...
                                    newH()+newG, 0, 0]);
                                end
                        else
                            continue;
                        end
                    else
                        nextG = nextNode.getAStarG();
                        nextH = nextNode.getAStarH();                        
                        [~,loc0]= ismember(0, obj.container.IDs);
                        if (loc0~=0) % space available
                            obj.container.IDs(loc0) = double(successorID);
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
                        else % no space available
                            obj.pathFound = false;
                            return;
                        end
                    end
              end
            f = true;            
            end
         end
         
    end
    
    
end