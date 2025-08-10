Queue는 Last In Last Out.

topNodePtr는 Last In된 node의 주소를 가리킴.

pop을 진행하려면, topNodePtr가 가리키는 Node를 활용하여 First In된 Node를 찾고 메모리 주소를 delete하면 됨.

=======================

Stack은 구현하기 괜찮아.
push는 그냥 구현하면 돼
그리고 pop은 마지막에 push한 node의 주소만 알고 있으면 돼.

근데 문제는 Queue야.
조건 : 첫번째 노드를 판단하는 기준은 노드가 가르키는 다음 노드가 nullptr이어야해.

위 조건을 적용하여 큐를 Linked List로 구현하면 pop 함수는 구조상 pop되는 노드와 pop되는 노드를 가리키는 노드도 예외처리 해야해.

그렇기에 pop 함수를 진행할 땐, pop되는 노드를 가리키는 노드에서 진행해야돼.

근데, 위 사항은 node가 2개 이상일때를 가정한거라서 node가 1개일때의 예외처리를 해야해.

그래서 node가 하나일 땐 그냥 top node에서 return하고 메모리 해제 진행함.
