#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <mutex>

template <typename T>
class TreeSet;

template <typename T>
class TreeSetNode
{
private:
    // 节点自己的id.
    uint64_t m_nNodeId;

    // 节点名称..
    CString m_strNodeName;

    // 指向父节点
    TreeSetNode<T>* m_pParent;

    // 节点数据..
    T* m_objNodeData;
    
    // 子节点...(这里保存指针)
    std::vector<TreeSetNode<T>*> m_veChildren;

    // 视情况 进行数据保护...
    friend class TreeSet<T>;

public:
    
    TreeSetNode(uint64_t id, TreeSetNode<T> *parent, LPCTSTR name)
        : m_nNodeId(id), m_pParent(parent), m_strNodeName(name)
    {
        m_objNodeData = nullptr;
    }

    ~TreeSetNode()
    {
        if (m_objNodeData != nullptr)
        {
            delete m_objNodeData;
            m_objNodeData = nullptr;
        }
    }

    uint64_t getId() { return m_nNodeId; }

    LPCTSTR getNodeName() { return m_strNodeName.GetString(); }

    // 添加子节点
    void addChild(TreeSetNode<T> * child)
    {
        if (child == nullptr)
        {
            xlog("child is nullptr...");
            return;
        }
        child->setParent(this);

        auto iter = std::find_if(
            m_veChildren.begin(), m_veChildren.end(),
            [child](TreeSetNode<T>*& node)->bool{
                return child == node;
            });
        if (iter != m_veChildren.end())
        {
            // 已经存在了...
            xlog("already exist...");
            return;
        }
        xlog("node [%llu] push child %llu", m_nNodeId, child->getId());
        m_veChildren.push_back(child);
    }

    // 删除子节点
    bool removeChild(TreeSetNode<T>* child)
    {
        if (child == nullptr)
        {
            return false;
        }
        xlog("%llu remove %llu", m_nNodeId, child->getId());
        auto it = std::find_if(
            m_veChildren.begin(), m_veChildren.end(),
            [&child](TreeSetNode<T>*& element)
            {
                return child == element;
            });

        if (it == m_veChildren.end())
        {
            return false;
        }
        m_veChildren.erase(it);
        
        return true;
    }

    // 获取父节点
    TreeSetNode<T>* getParent() const
    {
        return m_pParent;
    }

    // 获取子节点列表
    const vector<TreeSetNode<T>*>& getChildren() const
    {
        return m_veChildren;
    }

    // 获取兄弟节点（不包括自己）
    std::vector<TreeSetNode<T> *> getSiblings() const
    {
        vector<TreeSetNode<T>*> siblings;
        if (m_pParent == nullptr) 
        {
            return siblings; // 根节点没有兄弟
        }
        TreeSetNode<T>* parent = getParent();
        vector<TreeSetNode<T>*>& childs = parent->getChildren();

        for (TreeSetNode<T>*& node : childs)
        {
            if (node != this)
            {
                siblings.push_back(node);
            }
        }
        return siblings;
    }

    void setNodeData(T &data)
    {
        if (!m_objNodeData)
        {
            m_objNodeData = new T();
        }
        *m_objNodeData = data;
    }

    T* getNodeData()
    {
        return m_objNodeData;
    }
private:
    //设置新的 父节点..
    void setParent(TreeSetNode<T>* parent)
    {
        m_pParent = parent;
    }
};

template <typename T>
class TreeSet{
private:
    mutex m_cs_NodeSeqIdx;

    uint64_t m_nNodeSeqIdx;

    unordered_map<uint64_t, TreeSetNode<T>> m_TreeNodeMap;

public:
    TreeSet()
    {
        m_nNodeSeqIdx = 1000;
    }

    ~TreeSet()
    {

    }
    
    bool IsRootId(uint64_t idx) 
    {
        TreeSetNode<T> *p = getNode(idx);
        if (p == nullptr)
        {
            return false;
        }
        return !p->getParent();
    }

    uint64_t addNode(uint64_t parent, LPCTSTR name, uint64_t nodeId)
    {
        if (nodeId != 0)
        {
            // 指定了节点 id... 需检查有效性, 不能和现存的冲突.
            if (m_TreeNodeMap.find(nodeId) != m_TreeNodeMap.end())
            {
                // 指定 id 已经存在 。。返回失败；
                return 0;
            }
        }

        if (parent == 0)
        {
            // 加入根节点
            nodeId = getNextSeq(nodeId);
            // 根节点没有父节点...
            m_TreeNodeMap.emplace(nodeId, TreeSetNode<T>(nodeId, nullptr, name));
            // 返回加入的节点id....
            return nodeId;
        }

        // 非根节点.
        auto *parentNode = getNode(parent);
        if (parentNode == nullptr)
        {
            // 找不到父节点。
            return 0;
        }

        nodeId = getNextSeq(nodeId);
        
        m_TreeNodeMap.emplace(nodeId, TreeSetNode<T>(nodeId, parentNode, name));

        parentNode->addChild(&m_TreeNodeMap.at(nodeId));

        return nodeId;
    }

    /**
     * 移除节点。
     * 注意！！！
     * 这里要考虑移除后的 子数据如何处理？，子节点 目前逻辑是 全部移动到当前节点的 父节点 下面，层级收缩一级
     * 也可以考虑全部移除(这里要慎重考虑)
     */
    bool remove(uint64_t idx)
    {
        if (idx <= 0)
        {
            return false;
        }

        auto it = m_TreeNodeMap.find(idx);
        if (it == m_TreeNodeMap.end())
        {
            return false;
        }
        // 获取自己的父节点。。以及 自己的 子节点...
        TreeSetNode<T>* parent = it->second.getParent();
        const vector<TreeSetNode<T>*>& children = it->second.getChildren();
        // 设置自己的子节点的 父节点 为 自己的父节点.
        for (auto x : children)
        {
            // 向自己的父节点加入自己的子节点.. 内部自动设置节点的父节点
            if (parent == nullptr)
            {
                // 删除的是根节点。。
                xlog("警告！！执行了移除根节点操作....");
                x->setParent(nullptr);
            }
            else
            {
                parent->addChild(x);
            }
        }
        
        // 从父节点移除自己..
        if (!parent->removeChild(&it->second))
        {
            return false;
        }
        // 移除 map 中的数据(数据本体)...
        m_TreeNodeMap.erase(it);

        return true;
    }

    LPCTSTR getNodeName(uint64_t idx)
    {
        TreeSetNode<T>* node = getNode(idx);
        if (node == nullptr)
        {
            return _T("");
        }
        return node->m_strNodeName.GetString();
    }

    uint64_t getParentId(uint64_t idx)
    {
        if (idx == 0)
        {
            return 0;
        }

        TreeSetNode<T>* node = getNode(idx);
        if (node == nullptr)
        {
            return 0;
        }
        TreeSetNode<T>* parent = node->getParent();
        if (parent == nullptr)
        {
            return 0;
        }

        return parent->getId();
    }

    // 获取顶层的 节点id(也就是根节点)
    uint64_t getParentTopId(uint64_t idx)
    {
        int32_t loopCount = 0;

        TreeSetNode<T> *parent = nullptr;
        TreeSetNode<T> *current = getNode(idx);
        if (current == nullptr)
        {
            return 0;
        }
        // 递归到 父节点为 nullptr 即就是 根节点...
        while (parent = current->getParent())
        {
            if (loopCount++ > 20)
            {
                xlog("Find node(%llu) Top Id loop exception.", idx);
                return 0;
            }
            // 继续递归..
            current = parent;
        }
        return current->getId();
    }

    bool hasChildren(uint64_t idx)
    {
        TreeSetNode<T>* node = getNode(idx);
        if (node == nullptr)
        {
            return false;
        }
        return node->m_veChildren.size() > 0;
    }

    bool getChildrens(uint64_t idx, vector<uint64_t>& childrens)
    {
        TreeSetNode<T>* node = getNode(idx);
        if (node == nullptr)
        {
            return false;
        }

        childrens.clear();
        vector<TreeSetNode<T>*> childs = node->getChildren();
        for (TreeSetNode<T>*& x : childs)
        {
            if (x == nullptr)
            {
                continue;
            }
            uint64_t childId = x->getId();
            if (childId == 0)
            {
                continue;
            }

            childrens.push_back(childId);
        }

        return true;
    }

    bool setNodeParent(uint64_t idx, uint64_t parentId)
    {
        TreeSetNode<T>* node = getNode(idx);
        if (node == nullptr)
        {
            xlog("当前节点不存在，%llu", idx);
            return false;
        }
        
        // 获取新的父节点...
        TreeSetNode<T>* parent = getNode(parentId);
        if (parent == nullptr)
        {
            xlog("无法查找父节点, %llu", parentId);
            return false;
        }

        // 从原父节点移除。。。
        TreeSetNode<T>* oldParent = node->getParent();
        if (oldParent == nullptr)
        {
            xlog("原父节点不存在，%llu", idx);
            return false;
        }
        if (!oldParent->removeChild(node))
        {
            xlog("从原父节点移除失败，%llu， old parent: ", idx);
            return false;
        }
        
        parent->addChild(node);

        return true;
    }

    bool setNodeData(uint64_t idx, T& data)
    {
        auto node = getNode(idx);
        if (!node)
        {
            return false;
        }
        node->setNodeData(data);

        return true;
    }

    T* getNodeData(uint64_t idx)
    {
        auto *node = getNode(idx);
        if (!node)
        {
            return nullptr;
        }

        return node->getNodeData();
    }

    vector<T*> getAllNodeData()
    {
        vector<T*> vec;
        for (auto& x : m_TreeNodeMap)
        {
            if (!IsRootId(x.first))
            {
                vec.push_back(x.second.getNodeData());
            }
        }
        return vec;
    }

private:
    // 返回自增序列
    uint64_t getNextSeq(uint64_t idx)
    {
        uint64_t nRealSeq = 0;
        lock_guard<mutex> lock(m_cs_NodeSeqIdx);
        if (idx > 0)
        {
            if (idx >= m_nNodeSeqIdx)
            {
                // 更新自增序列..
                m_nNodeSeqIdx = idx + 1;
            }
            return idx;
        }

        return m_nNodeSeqIdx++;
    }

    /**
     * 获取 节点指针。
     * @param nodeId 节点id
     *
     * @return 有效的指针 或者 nullptr
     */
    TreeSetNode<T>* getNode(uint64_t nodeId)
    {
        auto it = m_TreeNodeMap.find(nodeId);
        if (it == m_TreeNodeMap.end())
        {
            return nullptr;
        }
        return &it->second;
    }
};