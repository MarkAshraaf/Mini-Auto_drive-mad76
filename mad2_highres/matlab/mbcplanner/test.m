%%
%% Test OptimNode, OptimNodeKey, containers.Map, nav.algs.internal.PriorityQueue
%%

clear variables;

% hash map for complete set
set = containers.Map('KeyType', 'uint32', 'ValueType', 'any');

% priority queue for open set
% id,parent_id,'fScore','gScore' and 'hScore'
openHeap = nav.algs.internal.PriorityQueue(5);

iterMax = 10000; % number of random nodes

for i = 1:iterMax
    while true % ensure that new random key does not yet exist in hash map
        node = OptimNode(0, rand() * 2.7, rand() * 1.8, rand() * 2*pi - pi); % create random node
        node.sumDist = rand(); % set random F value
        if ~set.isKey(node.key().hash()) % key does not yet exist
            break;
        end
    end
    set(node.key().hash()) = node; % push node to hash map
    assert(set(node.key().hash()) == node); % check if last command worked
    openHeap.push([ double(node.key().hash()), double(node.key().hash()-1), node.getF(), 0, 0 ]); % push node to open set
end

fArr = zeros(1, iterMax);
for i = 1:iterMax
    heapNode = openHeap.top(); % get key hash of best node from open set (lowest F value)
    openHeap.pop(); % remove best node from open set
    keyHash = uint32(heapNode(1)); % retrieve key hash
    node = set(keyHash); % retrieve node from open set
    fArr(i) = node.getF(); % store F value of node in array
end
assert(all(diff(fArr) > 0)); % check if F values are ascending



